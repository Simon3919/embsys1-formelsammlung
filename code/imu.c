// Beschleunigung über I2C aus einem Sensor lesen (STM32 HAL)
#include <stdint.h>
#include <stdbool.h>
#include "main.h"
#include "imu.h"

bool imu_lesen(int16_t a[3]) {
//<<imu
  uint8_t b[6];                         // x, y, z zu 2 Byte
  if (HAL_OK != HAL_I2C_Mem_Read(&hi2c1, ADR << 1, REG_X,
        I2C_MEMADD_SIZE_8BIT, b, 6, 100))  return false;
  for (int i = 0; i < 3; i++)           // Low-Byte zuerst
    a[i] = (int16_t)(b[2*i+1] << 8 | b[2*i]);
//>>imu
  return true;
}
