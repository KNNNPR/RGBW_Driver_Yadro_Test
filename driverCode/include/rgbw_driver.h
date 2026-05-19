#ifndef RGBW_DRIVER_H
#define RGBW_DRIVER_H

#include <stdbool.h>
#include <stdint.h>

#include "i2c_driver.h"

/**
 * @file rgbw_driver.h
 * @brief RGBW LED controller driver interface.
 */

#define RGBW_I2C_ADDR_AD_GND  (0x3CU)
#define RGBW_I2C_ADDR_AD_SCL  (0x3DU)
#define RGBW_I2C_ADDR_AD_SDA  (0x3EU)
#define RGBW_I2C_ADDR_AD_VCC  (0x3FU)

#define RGBW_REG_SHUTDOWN     (0x00U)
#define RGBW_REG_UPDATE       (0x25U)
#define RGBW_REG_LED_CTRL_D1  (0x2AU)
#define RGBW_REG_LED_CTRL_D2  (0x2BU)
#define RGBW_REG_LED_CTRL_D3  (0x2CU)
#define RGBW_REG_LED_CTRL_D4  (0x2DU)
#define RGBW_REG_GLOBAL_CTRL  (0x4AU)

#define RGBW_NORMAL_MODE      (0x01U)

#define RGBW_UPDATE_VALUE     (0x00U)

#define RGBW_LED_OFF          (0x00U)
#define RGBW_LED_ON           (0x01U)

#define RGBW_CURRENT_IMAX     (0x00U)

#define RGBW_LED_ON_IMAX      (RGBW_LED_ON | RGBW_CURRENT_IMAX)

#define RGBW_GLOBAL_NORMAL    (0x00U)
#define RGBW_GLOBAL_SHUTDOWN  (0x01U)

/**
 * @brief RGBW output channel identifier.
 */
typedef enum
{
    RGBW_CHANNEL_D1 = 0U,
    RGBW_CHANNEL_D2 = 1U,
    RGBW_CHANNEL_D3 = 2U,
    RGBW_CHANNEL_D4 = 3U,
    RGBW_CHANNEL_MAX = 4U
} RGBW_Channel_t;

/**
 * @brief Initializes the RGBW LED controller.
 *
 * The function initializes the selected I2C bus, switches the RGBW controller
 * to normal operation mode, and disables all LEDs using the global control
 * register.
 *
 * @param i2c_ch I2C channel used for communication.
 * @param i2c_freq I2C bus frequency mode.
 * @param i2c_addr 7-bit I2C slave address of the RGBW controller.
 * @return I2C_Error_t Operation status.
 */
I2C_Error_t RGBW_Init(
    I2C_Ch_t i2c_ch,
    I2C_Freq_t i2c_freq,
    uint8_t i2c_addr
);

/**
 * @brief Enables or disables one RGBW output channel.
 *
 * The function writes to the selected LED Control Register and then applies
 * the change through the Update Register.
 *
 * @param i2c_ch I2C channel used for communication.
 * @param i2c_addr 7-bit I2C slave address of the RGBW controller.
 * @param channel Output channel to control.
 * @param enabled true to enable the channel, false to disable it.
 * @return I2C_Error_t Operation status.
 */
I2C_Error_t RGBW_SetChannelEnabled(
    I2C_Ch_t i2c_ch,
    uint8_t i2c_addr,
    RGBW_Channel_t channel,
    bool enabled
);

/**
 * @brief Enables or disables all LEDs globally.
 *
 * The function uses the Global Control Register. Passing false enables global
 * LED shutdown. Passing true returns the controller to global normal mode.
 *
 * @param i2c_ch I2C channel used for communication.
 * @param i2c_addr 7-bit I2C slave address of the RGBW controller.
 * @param enabled true for global normal mode, false for global LED shutdown.
 * @return I2C_Error_t Operation status.
 */
I2C_Error_t RGBW_SetAllEnabled(
    I2C_Ch_t i2c_ch,
    uint8_t i2c_addr,
    bool enabled
);

#endif
