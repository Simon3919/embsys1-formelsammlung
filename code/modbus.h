#ifndef MODBUS_H
#define MODBUS_H
#include <stdint.h>
int mb_lesen(const uint8_t *f, int len, uint8_t adr, uint16_t *reg);
#endif
