// Antwort eines Modbus-RTU-Slaves auf FC 03 oder 04 prüfen und die Register lesen
#include <stdint.h>
#include "crc.h"
#include "modbus.h"

//<<lesen
int mb_lesen(const uint8_t *f, int len, uint8_t adr,
             uint16_t *reg) {            // 0 = gut
  if (len < 5 || f[0] != adr || crc16(f, len)) return -1;
  if (f[1] & 0x80) return f[2];          // Exception Code
  if (f[2] != len - 5) return -1;        // Anzahl Bytes
  for (int i = 0; i < f[2] / 2; i++)     // High-Byte zuerst
    reg[i] = (uint16_t)(f[3+2*i] << 8 | f[4+2*i]);
  return 0;
}
//>>lesen
