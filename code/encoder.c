// Drehzahl aus der Zählerdifferenz eines 16-Bit-Timers im Encoder-Mode
#include <stdint.h>
#include "encoder.h"

//<<encoder
float drehzahl(uint16_t cnt) {       // alle TS Sekunden
  static uint16_t alt;
  int16_t d = (int16_t)(cnt - alt);  // stimmt bei Überlauf
  alt = cnt;
  return d * 60.0f / (4 * PPR * TS); // U/min, TI12: 4x
}
//>>encoder
