#ifndef IMU_H
#define IMU_H
#include <stdint.h>
#include <stdbool.h>
#define ADR   0x68      // 7-Bit-Adresse des Sensors
#define REG_X 0x28      // erstes Datenregister
extern I2C_HandleTypeDef hi2c1;
bool imu_lesen(int16_t a[3]);
#endif
