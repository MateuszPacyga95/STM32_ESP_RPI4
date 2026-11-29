

#ifndef INC_BME680_H
#define INC_BME680_H

#include "spi.h"


typedef enum
{
    BME680_SLEEP_MODE = 0,
    BME680_FORCED_MODE = 1
} BME680_Mode;

typedef enum
{
    BME680_OVERSAMPLING_NONE = 0,
    BME680_OVERSAMPLING_1X = 1,
    BME680_OVERSAMPLING_2X = 2,
    BME680_OVERSAMPLING_4X = 3,
    BME680_OVERSAMPLING_8X = 4,
    BME680_OVERSAMPLING_16X = 5
} BME680_Oversampling;




typedef enum
{
    BME680_OK = 0,
    BME680_ERROR = 1
} BME680_Status;

typedef struct BME680_HandleTypeDef
    {
        SPI_HandleTypeDef *hspi;
        uint8_t address;
        int32_t t_fine;
        

        //caliration data
        uint16_t par_t1;
        int16_t par_t2;
        int8_t par_t3;
        uint16_t par_h1;
        uint16_t par_h2;
        int8_t par_h3;
        int8_t par_h4;
        int8_t par_h5;
        uint8_t par_h6;
        int8_t par_h7;
        int8_t par_wwwwh1;
        int16_t par_gh2;
        int8_t par_gh3;
        uint16_t par_p1;
        int16_t par_p2;
        int8_t par_p3;
        int16_t par_p4;
        int16_t par_p5;
        int8_t par_p6;
        int8_t par_p7;
        int16_t par_p8;
        int16_t par_p9;
        uint8_t par_p10;
        BME680_Status (*read_cb_8)(struct BME680_HandleTypeDef *bme680, uint8_t tx, uint8_t *retValue);
        BME680_Status (*write_cb_8)(struct BME680_HandleTypeDef *bme680, uint8_t regAddr, uint8_t value);
        void(*delay_cb)(uint32_t delay_ms);
    } BME680_HandleTypeDef;



typedef struct
{
    uint16_t gas_raw;   /* 10-bit gas ADC: 0..1023 */
    uint8_t gas_range;  /* 0..15 */
    uint8_t gas_valid;  /* 0 lub 1 */
    uint8_t heat_stab;  /* 0 lub 1 */
} BME680_GasSample;

BME680_Status BME680_Init(BME680_HandleTypeDef *bme680, SPI_HandleTypeDef *hspi);
BME680_Status BME680_SetMode(BME680_HandleTypeDef *bme680, BME680_Mode mode);
BME680_Status BME680_ReadTemperature(BME680_HandleTypeDef *bme680, int32_t *temperature);
BME680_Status BME680_ReadHumidity(BME680_HandleTypeDef *bme680, int32_t *humidity);
BME680_Status BME680_ReadPressure(BME680_HandleTypeDef *bme680, int32_t *pressure);
BME680_Status BME680_SetTemperatureOversampling(BME680_HandleTypeDef *bme680, BME680_Oversampling oversampling);
BME680_Status BME680_SetHumidityOversampling(BME680_HandleTypeDef *bme680, BME680_Oversampling oversampling);
BME680_Status BME680_SetPressureOversampling(BME680_HandleTypeDef *bme680, BME680_Oversampling oversampling);
BME680_Status BME680_ReadGasRaw(BME680_HandleTypeDef *bme680,uint16_t *gas_raw);

#endif /* INC_BME680_H */




