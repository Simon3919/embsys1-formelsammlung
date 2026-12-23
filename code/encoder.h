#ifndef ENCODER_H
#define ENCODER_H
#include <stdint.h>
#define PPR 500       // Impulse pro Umdrehung und Kanal
#define TS 0.01f      // Messperiode in s
float drehzahl(uint16_t cnt);
#endif
