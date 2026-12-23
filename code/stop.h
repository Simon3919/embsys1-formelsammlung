#ifndef STOP_H
#define STOP_H
#include <stdint.h>
#include <stdbool.h>
extern volatile bool wach;
extern IWDG_HandleTypeDef hiwdg;
extern RTC_HandleTypeDef hrtc;
void SystemClock_Config(void);
void messen(void);
void logger(void);
void schlafen_standby(uint32_t zustand);
#endif
