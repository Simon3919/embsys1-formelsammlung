// Look-up-Tabelle mit linearer Interpolation
#include <stdint.h>
#include "lut.h"
#define N 5
static const uint16_t X[N] = {   0, 1000, 2000, 3000, 4095 };  // ADC-Wert, steigend
static const int16_t  Y[N] = { -400,  520, 1610, 3150, 8000 }; // Temperatur in 0.01 °C

//<<lut
int16_t lut(uint16_t x) {        // X[] muss steigend sein
  if (x <= X[0]) return Y[0];
  for (uint8_t i = 1; i < N; i++)
    if (x <= X[i])               // zwischen i-1 und i
      return Y[i-1] + (int32_t)(Y[i] - Y[i-1])
                    * (x - X[i-1]) / (X[i] - X[i-1]);
  return Y[N-1];                 // über dem Bereich
}
//>>lut
