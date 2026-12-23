#ifndef TASTER_H
#define TASTER_H
#include <stdint.h>
#include <stdbool.h>
#ifdef USE_HAL_DRIVER
#include "main.h"
#else                       // Attrappen für den Test auf dem PC
#define BTN_PORT 0
#define BTN_PIN  1
int HAL_GPIO_ReadPin(int port, uint16_t pin);
uint32_t HAL_GetTick(void);
#endif
bool gedrueckt(void);
#endif
