#include "../include/rgbw_driver.h"

#include <stdio.h>

int main(void)
{
    I2C_Error_t err = I2C_ERR_SUCCESS;

    err = RGBW_Init(
        I2C_CH0,
        I2C_FREQ_100_KHZ,
        RGBW_I2C_ADDR_AD_GND
    );

    if (err != I2C_ERR_SUCCESS)
    {
        printf("RGBW_Init failed: %u\n", (unsigned)err);
        return 1;
    }

    printf("RGBW_Init success\n");

    err = RGBW_SetAllEnabled(
        I2C_CH0,
        RGBW_I2C_ADDR_AD_GND,
        true
    );

    if (err != I2C_ERR_SUCCESS)
    {
        printf("RGBW_SetAllEnabled(true) failed: %u\n", (unsigned)err);
        return 1;
    }

    printf("RGBW_SetAllEnabled(true) success\n");

    err = RGBW_SetChannelEnabled(
        I2C_CH0,
        RGBW_I2C_ADDR_AD_GND,
        RGBW_CHANNEL_D1,
        true
    );

    if (err != I2C_ERR_SUCCESS)
    {
        printf("RGBW_SetChannelEnabled(D1, true) failed: %u\n", (unsigned)err);
        return 1;
    }

    printf("RGBW_SetChannelEnabled(D1, true) success\n");

    err = RGBW_SetChannelEnabled(
        I2C_CH0,
        RGBW_I2C_ADDR_AD_GND,
        RGBW_CHANNEL_D1,
        false
    );

    if (err != I2C_ERR_SUCCESS)
    {
        printf("RGBW_SetChannelEnabled(D1, false) failed: %u\n", (unsigned)err);
        return 1;
    }

    printf("RGBW_SetChannelEnabled(D1, false) success\n");

    err = RGBW_SetAllEnabled(
        I2C_CH0,
        RGBW_I2C_ADDR_AD_GND,
        false
    );

    if (err != I2C_ERR_SUCCESS)
    {
        printf("RGBW_SetAllEnabled(false) failed: %u\n", (unsigned)err);
        return 1;
    }

    printf("RGBW_SetAllEnabled(false) success\n");

    return 0;
}
