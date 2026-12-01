#ifndef BME680_FAKE_H
#define BME680_FAKE_H
#include <stdint.h>
#include <stdbool.h>
#include "bme680.h"

BME680_Status BME680_FakeWrite(BME680_HandleTypeDef *bme680,uint8_t regAddress,uint8_t value);

BME680_Status BME680_FakeRead(BME680_HandleTypeDef *bme680,uint8_t regAddress,uint8_t *retValue);
void BME680_FakeSetRegister(uint8_t regAddress, uint8_t value);
void BME680_FakeSetReadError(bool error);
void BME680_FakeSetWriteError(bool error);
void BME680_FakeReset(void);
#endif /* BME680_FAKE_H */