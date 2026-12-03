#ifndef INC_BME680_SPI_H
#define INC_BME680_SPI_H

#include "bme680.h"

BME680_Status BME680_SPI_ReadCallback(BME680_HandleTypeDef *bme680, uint8_t regAddr, uint8_t *retValue);
BME680_Status BME680_SPI_WriteCallback(BME680_HandleTypeDef *bme680, uint8_t regAddr, uint8_t value);
void BME680_HAL_DelayCallback(uint32_t delay_ms);

#endif /* INC_BME680_SPI_H */