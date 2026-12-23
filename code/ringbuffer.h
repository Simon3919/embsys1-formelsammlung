#ifndef RINGBUFFER_H
#define RINGBUFFER_H
#include <stdint.h>
#include <stdbool.h>
bool put(uint8_t c);
bool get(uint8_t *c);
#endif
