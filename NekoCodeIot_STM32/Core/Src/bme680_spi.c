#include "bme680_spi.h"
#include "spi.h"
#include "gpio.h"
#include <stddef.h>

#define BME680_SPI_MEM_PAGE0_VALUE  0x00U
#define BME680_SPI_MEM_PAGE1_VALUE  0x10U

#define BME680_REG_ID               0xD0U
#define BME680_REG_STATUS           0x73U

static SPI_HandleTypeDef *BME680_GetSpiHandle(BME680_HandleTypeDef *bme680);
static BME680_Status readSpi8bitRegister(BME680_HandleTypeDef *bme680, uint8_t regAddress, uint8_t *outValue);
static BME680_Status setSpiMemoryPage(SPI_HandleTypeDef *spiHandle, uint8_t regAddr);
static BME680_Status writeSpiRegister(BME680_HandleTypeDef *bme680, uint8_t regAddr, uint8_t value);
static BME680_Status writeSpiRegisterRaw(SPI_HandleTypeDef *spiHandle, uint8_t regAddr, uint8_t value);

static SPI_HandleTypeDef *BME680_GetSpiHandle(BME680_HandleTypeDef *bme680)
{
    if (bme680 == NULL || bme680->config.user_context == NULL) {
        return NULL;
    }

    return (SPI_HandleTypeDef *)bme680->config.user_context;
}

void BME680_HAL_DelayCallback(uint32_t delay_ms)
{
    HAL_Delay(delay_ms);
}

BME680_Status BME680_SPI_ReadCallback(BME680_HandleTypeDef *bme680,
                                      uint8_t regAddr,
                                      uint8_t *retValue)
{
    return readSpi8bitRegister(bme680, regAddr, retValue);
}

BME680_Status BME680_SPI_WriteCallback(BME680_HandleTypeDef *bme680,
                                       uint8_t regAddr,
                                       uint8_t value)
{
    return writeSpiRegister(bme680, regAddr, value);
}

static BME680_Status readSpi8bitRegister(BME680_HandleTypeDef *bme680,
                                         uint8_t regAddress,
                                         uint8_t *outValue)
{
    SPI_HandleTypeDef *spiHandle = BME680_GetSpiHandle(bme680);
    uint8_t rxByte = 0;

    if (spiHandle == NULL || outValue == NULL) {
        return BME680_ERROR;
    }

    if (regAddress != BME680_REG_STATUS &&
        BME680_OK != setSpiMemoryPage(spiHandle, regAddress)) {
        return BME680_ERROR;
    }
    regAddress |= 0x80U;

    HAL_GPIO_WritePin(SPI2_CS_GPIO_Port, SPI2_CS_Pin, GPIO_PIN_RESET);
    HAL_Delay(1U);
    if (HAL_SPI_Transmit(spiHandle, &regAddress, 1, HAL_MAX_DELAY) != HAL_OK) {
        HAL_GPIO_WritePin(SPI2_CS_GPIO_Port, SPI2_CS_Pin, GPIO_PIN_SET);
        return BME680_ERROR;
    }
    if (HAL_SPI_Receive(spiHandle, &rxByte, 1, HAL_MAX_DELAY) != HAL_OK) {
        HAL_GPIO_WritePin(SPI2_CS_GPIO_Port, SPI2_CS_Pin, GPIO_PIN_SET);
        return BME680_ERROR;
    }
    HAL_Delay(1U);
    HAL_GPIO_WritePin(SPI2_CS_GPIO_Port, SPI2_CS_Pin, GPIO_PIN_SET);

    *outValue = rxByte;
    return BME680_OK;
}

static BME680_Status setSpiMemoryPage(SPI_HandleTypeDef *spiHandle,
                                      uint8_t regAddr)
{
    uint8_t pageValue = BME680_SPI_MEM_PAGE0_VALUE;

    /* Low-address registers are on SPI page 1. Chip ID is a page-0 exception. */
    if (regAddr < 0x80U &&
        regAddr != BME680_REG_ID &&
        regAddr != BME680_REG_STATUS) {
        pageValue = BME680_SPI_MEM_PAGE1_VALUE;
    }

    return writeSpiRegisterRaw(spiHandle, BME680_REG_STATUS, pageValue);
}

static BME680_Status writeSpiRegister(BME680_HandleTypeDef *bme680,
                                      uint8_t regAddr,
                                      uint8_t value)
{
    SPI_HandleTypeDef *spiHandle = BME680_GetSpiHandle(bme680);

    if (spiHandle == NULL) {
        return BME680_ERROR;
    }

    if (regAddr != BME680_REG_STATUS &&
        BME680_OK != setSpiMemoryPage(spiHandle, regAddr)) {
        return BME680_ERROR;
    }

    /* The SPI read/write bit is clear for a write transaction. */
    return writeSpiRegisterRaw(spiHandle, regAddr & 0x7FU, value);
}

static BME680_Status writeSpiRegisterRaw(SPI_HandleTypeDef *spiHandle,
                                         uint8_t regAddr,
                                         uint8_t value)
{
    uint8_t txBuffer[2] = {regAddr, value};

    if (spiHandle == NULL) {
        return BME680_ERROR;
    }

    HAL_GPIO_WritePin(SPI2_CS_GPIO_Port, SPI2_CS_Pin, GPIO_PIN_RESET);
    HAL_Delay(1U);

    if (HAL_SPI_Transmit(spiHandle, txBuffer, 2, HAL_MAX_DELAY) != HAL_OK) {
        HAL_GPIO_WritePin(SPI2_CS_GPIO_Port, SPI2_CS_Pin, GPIO_PIN_SET);
        return BME680_ERROR;
    }

    HAL_Delay(1U);
    HAL_GPIO_WritePin(SPI2_CS_GPIO_Port, SPI2_CS_Pin, GPIO_PIN_SET);
    return BME680_OK;
}
