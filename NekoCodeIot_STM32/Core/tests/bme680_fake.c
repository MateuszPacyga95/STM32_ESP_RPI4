
#include "bme680_fake.h"
#include "bme680.h"
#include <stdbool.h>

#include <stdint.h>
#include <stddef.h>



static uint8_t regTable[256];
static bool forceReadError = false;
static bool forceWriteError = false;



BME680_Status BME680_FakeRead(BME680_HandleTypeDef *bme680,uint8_t regAddress,uint8_t *retValue)
{
    if(bme680 == NULL || retValue == NULL)
    {
        return BME680_ERROR; // Return error if bme680 or retValue pointer is NULL
    }

    if(forceReadError)
    {
        return BME680_ERROR;
    }
    *retValue = regTable[regAddress];
    return BME680_OK;
}

void BME680_FakeSetRegister(uint8_t regAddress, uint8_t value)
{
    regTable[regAddress] = value;
}

void BME680_FakeSetReadError(bool error)
{
    forceReadError = error;
}

void BME680_FakeSetWriteError(bool error)
{
    forceWriteError = error;
}

void BME680_FakeReset(void)
{
    forceReadError = false;
    forceWriteError = false;
    for(int i = 0; i < 256; i++)
    {
        regTable[i] = 0;
    }
}

BME680_Status BME680_FakeWrite(BME680_HandleTypeDef *bme680,uint8_t regAddress,uint8_t value)
{
    if(bme680 == NULL)
    {
        return BME680_ERROR; // Return error if bme680 pointer is NULL
    }

    if(forceWriteError)
    {
        return BME680_ERROR;
    }
    regTable[regAddress] = value;
    return BME680_OK;
}