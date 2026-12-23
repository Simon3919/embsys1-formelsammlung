#ifndef CAN_H
#define CAN_H
#include <stdint.h>
#include <stdbool.h>
extern volatile bool neu;
void auswerten(uint32_t id, const uint8_t *d);
void can_start(FDCAN_HandleTypeDef *h);
void empfangen(FDCAN_HandleTypeDef *h);
#endif
