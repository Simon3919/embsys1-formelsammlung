// Datenlogger: schläft im Stop 1, der RTC weckt, der Watchdog überwacht (STM32G4)
#include <stdint.h>
#include <stdbool.h>
#include "main.h"
#include "stop.h"

void logger(void) {
//<<stop
  while (1) {
    if (wach) { wach = false;  messen(); }  // Flag vom RTC
    HAL_IWDG_Refresh(&hiwdg);       // Timeout > Schlafdauer
    HAL_SuspendTick();              // SysTick anhalten
    __disable_irq();                // sonst Wecker verpasst
    if (!wach) HAL_PWREx_EnterSTOP1Mode(PWR_STOPENTRY_WFI);
    __enable_irq();                 // WFI weckt trotz Sperre
    SystemClock_Config();           // läuft sonst mit HSI16
    HAL_ResumeTick();
  }
//>>stop
}

void schlafen_standby(uint32_t zustand) {
//<<standby
  HAL_RTCEx_BKUPWrite(&hrtc, RTC_BKP_DR0, zustand);
  __HAL_PWR_CLEAR_FLAG(PWR_FLAG_WU);  // sonst sofort wach
  HAL_PWR_EnterSTANDBYMode();         // kehrt nicht zurück
//>>standby
}
