#include "bme680.h"
#include "bme680_fake.h"



void test_correct_chip_id(void)
{
    bme680_handle_t bme680;

    BME680_FakeReset();
    BME680_FakeSetRegister(0x61, 0xD0);


    BME680_Init(&bme680);
}