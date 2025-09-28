/*
 * SHT30.c
 *
 *  Created on: Sep 28, 2025
 *      Author: alexc
 */

#include "SHT30.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

// defined in main.c
extern I2C_HandleTypeDef hi2c1;
extern UART_HandleTypeDef huart2;

#define SHT30_ADDR (0x44 << 1) // 7-bit addr shifted left for HAL
#define CMD_MEASURE_HIGHREP {0x2C, 0x06}

SHT30SensorReading SHT30_Read(void)
{
    SHT30SensorReading reading = {0};
    uint8_t cmd[2] = CMD_MEASURE_HIGHREP;
    uint8_t data[6] = {0};

    // send measurement command
    if (HAL_I2C_Master_Transmit(&hi2c1, SHT30_ADDR, cmd, 2, HAL_MAX_DELAY) != HAL_OK)
    {
        char errMsg[] = "I2C TX failed!\r\n";
        HAL_UART_Transmit(&huart2, (uint8_t*)errMsg, strlen(errMsg), HAL_MAX_DELAY);

        return reading; // fallback: zeros
    }

    // wait 20 ms
    HAL_Delay(20);

    // read 6 bytes
    if (HAL_I2C_Master_Receive(&hi2c1, SHT30_ADDR, data, 6, HAL_MAX_DELAY) != HAL_OK)
    {
        char errMsg[] = "I2C RX failed!\r\n";
        HAL_UART_Transmit(&huart2, (uint8_t*)errMsg, strlen(errMsg), HAL_MAX_DELAY);

        return reading; // fallback: zeros
    }

    // parse raw data
    uint16_t raw_temp = (data[0] << 8) | data[1];
    uint16_t raw_hum  = (data[3] << 8) | data[4];

    // convert to physical values
    float temperature = -45.0f + 175.0f * ((float)raw_temp / 65535.0f);
    float humidity    = 100.0f * ((float)raw_hum / 65535.0f);

    // round and store
    reading.temperature = roundf(temperature * 10.0f) / 10.0f;
    reading.humidity    = (int)roundf(humidity);

    return reading;
}
