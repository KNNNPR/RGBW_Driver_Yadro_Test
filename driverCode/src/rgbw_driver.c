#include "../include/rgbw_driver.h"

I2C_Error_t RGBW_Init(
    I2C_Ch_t i2c_ch,
    I2C_Freq_t i2c_freq,
    uint8_t i2c_addr
)
{
    I2C_Error_t err = I2C_ERR_SUCCESS;
    uint8_t data[2];

    err = I2C_Init(i2c_ch, i2c_freq);
    if (err != I2C_ERR_SUCCESS)
    {
        return err;
    }

    data[0] = RGBW_REG_SHUTDOWN;
    data[1] = RGBW_NORMAL_MODE;

    err = I2C_Start(i2c_ch, i2c_addr, I2C_DIR_WRITE);
    if (err != I2C_ERR_SUCCESS)
    {
        return err;
    }

    err = I2C_Write(i2c_ch, data, 2U);
    if (err != I2C_ERR_SUCCESS)
    {
        (void)I2C_Stop(i2c_ch);
        return err;
    }

    err = I2C_Stop(i2c_ch);
    if (err != I2C_ERR_SUCCESS)
    {
        return err;
    }

    data[0] = RGBW_REG_GLOBAL_CTRL;
    data[1] = RGBW_GLOBAL_SHUTDOWN;

    err = I2C_Start(i2c_ch, i2c_addr, I2C_DIR_WRITE);
    if (err != I2C_ERR_SUCCESS)
    {
        return err;
    }

    err = I2C_Write(i2c_ch, data, 2U);
    if (err != I2C_ERR_SUCCESS)
    {
        (void)I2C_Stop(i2c_ch);
        return err;
    }

    err = I2C_Stop(i2c_ch);
    if (err != I2C_ERR_SUCCESS)
    {
        return err;
    }

    return I2C_ERR_SUCCESS;
}

I2C_Error_t RGBW_SetChannelEnabled(
    I2C_Ch_t i2c_ch,
    uint8_t i2c_addr,
    RGBW_Channel_t channel,
    bool enabled
)
{
    I2C_Error_t err = I2C_ERR_SUCCESS;
    uint8_t data[2];
    uint8_t reg_addr = 0U;
    uint8_t reg_value = RGBW_LED_OFF;

    switch (channel)
    {
        case RGBW_CHANNEL_D1:
            reg_addr = RGBW_REG_LED_CTRL_D1;
            break;

        case RGBW_CHANNEL_D2:
            reg_addr = RGBW_REG_LED_CTRL_D2;
            break;

        case RGBW_CHANNEL_D3:
            reg_addr = RGBW_REG_LED_CTRL_D3;
            break;

        case RGBW_CHANNEL_D4:
            reg_addr = RGBW_REG_LED_CTRL_D4;
            break;

        default:
            return I2C_ERR_BAD_PARAMS;
    }

    if (enabled)
    {
        reg_value = RGBW_LED_ON_IMAX;
    }

    data[0] = reg_addr;
    data[1] = reg_value;

    err = I2C_Start(i2c_ch, i2c_addr, I2C_DIR_WRITE);
    if (err != I2C_ERR_SUCCESS)
    {
        return err;
    }

    err = I2C_Write(i2c_ch, data, 2U);
    if (err != I2C_ERR_SUCCESS)
    {
        (void)I2C_Stop(i2c_ch);
        return err;
    }

    err = I2C_Stop(i2c_ch);
    if (err != I2C_ERR_SUCCESS)
    {
        return err;
    }

    data[0] = RGBW_REG_UPDATE;
    data[1] = RGBW_UPDATE_VALUE;

    err = I2C_Start(i2c_ch, i2c_addr, I2C_DIR_WRITE);
    if (err != I2C_ERR_SUCCESS)
    {
        return err;
    }

    err = I2C_Write(i2c_ch, data, 2U);
    if (err != I2C_ERR_SUCCESS)
    {
        (void)I2C_Stop(i2c_ch);
        return err;
    }

    err = I2C_Stop(i2c_ch);
    if (err != I2C_ERR_SUCCESS)
    {
        return err;
    }

    return I2C_ERR_SUCCESS;
}

I2C_Error_t RGBW_SetAllEnabled(
    I2C_Ch_t i2c_ch,
    uint8_t i2c_addr,
    bool enabled
)
{
    I2C_Error_t err = I2C_ERR_SUCCESS;
    uint8_t data[2];
    uint8_t reg_value = RGBW_GLOBAL_NORMAL;

    if (!enabled)
    {
        reg_value = RGBW_GLOBAL_SHUTDOWN;
    }

    data[0] = RGBW_REG_GLOBAL_CTRL;
    data[1] = reg_value;

    err = I2C_Start(i2c_ch, i2c_addr, I2C_DIR_WRITE);
    if (err != I2C_ERR_SUCCESS)
    {
        return err;
    }

    err = I2C_Write(i2c_ch, data, 2U);
    if (err != I2C_ERR_SUCCESS)
    {
        (void)I2C_Stop(i2c_ch);
        return err;
    }

    err = I2C_Stop(i2c_ch);
    if (err != I2C_ERR_SUCCESS)
    {
        return err;
    }

    return I2C_ERR_SUCCESS;
}
