#ifndef ADC_DMA_H
#define ADC_DMA_H
#include <stdint.h>
#define N 64
extern ADC_HandleTypeDef hadc1;
extern TIM_HandleTypeDef htim6;
void rechne(const uint16_t *x, uint16_t n);
void messen(void);
#endif
