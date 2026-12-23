// Timer startet den ADC, der DMA füllt den Puffer, die CPU rechnet auf der fertigen Hälfte
#include <stdint.h>
#include <stdbool.h>
#include "main.h"
#include "adc_dma.h"

//<<adc
uint16_t buf[2*N];                  // DMA Mode: Circular
volatile bool halb, ganz;
void HAL_ADC_ConvHalfCpltCallback(ADC_HandleTypeDef *h)
{ halb = true; }                    // buf[0 .. N-1] fertig
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *h)
{ ganz = true; }                    // buf[N .. 2N-1] fertig
void messen(void) {                 // aus main()
  HAL_ADC_Start_DMA(&hadc1, (uint32_t*)buf, 2*N);
  HAL_TIM_Base_Start(&htim6);        // Trigger zuletzt
  while (1) {
    if (halb) { halb = false;  rechne(&buf[0], N); }
    if (ganz) { ganz = false;  rechne(&buf[N], N); }
  }
}
//>>adc
