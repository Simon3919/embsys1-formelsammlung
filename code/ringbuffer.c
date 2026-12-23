// Ringbuffer: Interrupt schreibt, Hauptschleife liest
#include <stdint.h>
#include <stdbool.h>
#include "ringbuffer.h"

//<<ring
#define SIZE 16                        // Zweierpotenz!
#define MASK (SIZE - 1)                // 0b1111
static volatile uint8_t buf[SIZE], in, out;

bool put(uint8_t c) {
  uint8_t next = (in + 1) & MASK;
  if (next == out) return false;       // voll: 15 Werte
  buf[in] = c;  in = next;             // zuerst die Daten
  return true;
}
bool get(uint8_t *c) {
  if (in == out) return false;         // leer
  *c = buf[out];  out = (out + 1) & MASK;
  return true;
}
//>>ring
