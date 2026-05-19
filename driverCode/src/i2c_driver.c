#include "../include/i2c_driver.h"

#include <stdio.h>

I2C_Error_t I2C_Init(I2C_Ch_t i2c_ch, I2C_Freq_t i2c_freq)
{
    printf("I2C_Init: ch=%u, freq=%u\n", (unsigned)i2c_ch, (unsigned)i2c_freq);
    return I2C_ERR_SUCCESS;
}

I2C_Error_t I2C_Start(I2C_Ch_t i2c_ch, uint8_t i2c_addr, I2C_Dir_t direction)
{
    printf(
        "I2C_Start: ch=%u, addr=0x%02X, dir=%u\n",
        (unsigned)i2c_ch,
        (unsigned)i2c_addr,
        (unsigned)direction
    );

    return I2C_ERR_SUCCESS;
}

I2C_Error_t I2C_Stop(I2C_Ch_t i2c_ch)
{
    printf("I2C_Stop: ch=%u\n", (unsigned)i2c_ch);
    return I2C_ERR_SUCCESS;
}

I2C_Error_t I2C_Read(I2C_Ch_t i2c_ch, uint8_t* data_bytes, uint16_t length)
{
    (void)i2c_ch;
    (void)data_bytes;
    (void)length;

    return I2C_ERR_SUCCESS;
}

I2C_Error_t I2C_Write(I2C_Ch_t i2c_ch, const uint8_t* data_bytes, uint16_t length)
{
    uint16_t i = 0U;

    printf("I2C_Write: ch=%u, len=%u, data=", (unsigned)i2c_ch, (unsigned)length);

    for (i = 0U; i < length; ++i)
    {
        printf("0x%02X ", data_bytes[i]);
    }

    printf("\n");

    return I2C_ERR_SUCCESS;
}
