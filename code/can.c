// CAN-Empfang mit Filter und Interrupt (FDCAN, STM32G4)
#include <stdint.h>
#include <stdbool.h>
#include "main.h"
#include "can.h"

void can_start(FDCAN_HandleTypeDef *h) {
//<<filter
  FDCAN_FilterTypeDef f = {0};        // IdType: Standard-ID
  f.FilterType   = FDCAN_FILTER_MASK;  // oder _RANGE, _DUAL
  f.FilterConfig = FDCAN_FILTER_TO_RXFIFO0;
  f.FilterID1 = 0x120;  f.FilterID2 = 0x7F0;
  HAL_FDCAN_ConfigFilter(h, &f);
  HAL_FDCAN_ConfigGlobalFilter(h,      // alles andere weg
    FDCAN_REJECT, FDCAN_REJECT,
    FDCAN_REJECT_REMOTE, FDCAN_REJECT_REMOTE);
  HAL_FDCAN_Start(h);
  HAL_FDCAN_ActivateNotification(h,
    FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0);
//>>filter
}

//<<rx
void HAL_FDCAN_RxFifo0Callback(FDCAN_HandleTypeDef *h,
                               uint32_t its)
{ neu = true; }                        // volatile bool neu;
void empfangen(FDCAN_HandleTypeDef *h) {   // Hauptschleife
  FDCAN_RxHeaderTypeDef k;  uint8_t d[8];
  if (!neu) return;
  neu = false;                         // zuerst löschen
  while (HAL_FDCAN_GetRxFifoFillLevel(h, FDCAN_RX_FIFO0)) {
    HAL_FDCAN_GetRxMessage(h, FDCAN_RX_FIFO0, &k, d);
    auswerten(k.Identifier, d);
  }
}
//>>rx
