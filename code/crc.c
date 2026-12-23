// CRC-16 für Modbus RTU, bitweise
#include <stdint.h>
#include "crc.h"

//<<crc
uint16_t crc16(const uint8_t *p, uint16_t n) {
  uint16_t c = 0xFFFF;                    // Startwert
  while (n--) {
    c ^= *p++;
    for (uint8_t i = 0; i < 8; i++)       // LSB zuerst
      c = (c & 1) ? (c >> 1) ^ 0xA001 : c >> 1;
  }
  return c;           // zuerst Low-Byte senden, dann High
}
//>>crc
