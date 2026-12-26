// Taster entprellen und steigende Flanke erkennen
#include <stdint.h>
#include <stdbool.h>
#include "taster.h"

//<<taster
bool gedrueckt(void) {           // 1x true pro Druck
  static bool alt, stabil;  static uint32_t t0;
  // mit Pull-up ist gedrückt = 0: !HAL_GPIO_ReadPin(...)
  bool neu = HAL_GPIO_ReadPin(BTN_PORT, BTN_PIN);
  if (neu != alt) { alt = neu; t0 = HAL_GetTick(); }
  if (neu != stabil && HAL_GetTick() - t0 >= 50) {
    stabil = neu;                // seit 50 ms ruhig
    return neu;                  // nur steigende Flanke
  }
  return false;                  // prellt oder unverändert
}
//>>taster
