/*
 * uart.c
 *
 *  Created on: Sep 26, 2023
 *      Author: HaHuyen
 */
#include "uart.h"
#include <string.h>
#include <stdint.h>

uint8_t receive_buffer1 = 0;
uint8_t msg[100];

static void uart_SendFloatValue(float value, uint8_t decimals)
{
    if (decimals > 5)
    {
        decimals = 5;
    }

    if (value < 0)
    {
        uart_Rs232SendString((uint8_t *)"-");
        value = -value;
    }

    uint32_t scale = 1;
    for (uint8_t i = 0; i < decimals; i++)
    {
        scale *= 10;
    }

    uint32_t integer_part = (uint32_t)value;
    uint32_t fractional_part = (uint32_t)((value - (float)integer_part) * scale + 0.5f);

    sprintf((void *)msg, "%lu", (unsigned long)integer_part);
    uart_Rs232SendString(msg);

    if (decimals > 0)
    {
        uart_Rs232SendString((uint8_t *)".");
        sprintf((void *)msg, "%0*lu", decimals, (unsigned long)fractional_part);
        uart_Rs232SendString(msg);
    }
}

void uart_init_rs232()
{
    HAL_UART_Receive_IT(&huart1, &receive_buffer1, 1);
}

void uart_Rs232SendString(uint8_t *str)
{
    HAL_UART_Transmit(&huart1, str, strlen((char *)str), 10);
}

void uart_Rs232SendBytes(uint8_t *bytes, uint16_t size)
{
    HAL_UART_Transmit(&huart1, bytes, size, 10);
}

void uart_Rs232SendNum(uint32_t num)
{
    if (num == 0)
    {
        uart_Rs232SendString("0");
        return;
    }
    uint8_t num_flag = 0;
    int i;
    if (num < 0)
        uart_Rs232SendString("-");
    for (i = 10; i > 0; i--)
    {
        if ((num / mypow(10, i - 1)) != 0)
        {
            num_flag = 1;
            sprintf((void *)msg, "%d", num / mypow(10, i - 1));
            uart_Rs232SendString(msg);
        }
        else
        {
            if (num_flag != 0)
                uart_Rs232SendString("0");
        }
        num %= mypow(10, i - 1);
    }
}

void uart_Rs232SendNumPercent(uint32_t num)
{
    sprintf((void *)msg, "%ld", num / 100);
    uart_Rs232SendString(msg);
    uart_Rs232SendString(".");
    sprintf((void *)msg, "%ld", num % 100);
    uart_Rs232SendString(msg);
}

void uart_SendEnvironmentData(float power, const char *light, float temp, uint8_t humidity)
{
    uart_Rs232SendString((uint8_t *)"\r\n===== Environment Monitoring System =====\r\n");

    uart_Rs232SendString((uint8_t *)"Power: ");
    uart_SendFloatValue(power, 2);
    uart_Rs232SendString((uint8_t *)" mW\r\n");

    uart_Rs232SendString((uint8_t *)"Light: ");
    uart_Rs232SendString((uint8_t *)light);
    uart_Rs232SendString((uint8_t *)"\r\n");

    uart_Rs232SendString((uint8_t *)"Temperature: ");
    uart_SendFloatValue(temp, 2);
    uart_Rs232SendString((uint8_t *)" C\r\n");

    uart_Rs232SendString((uint8_t *)"Humidity: ");
    sprintf((void *)msg, "%d", humidity);
    uart_Rs232SendString(msg);
    uart_Rs232SendString((uint8_t *)" %\r\n");

    uart_Rs232SendString((uint8_t *)"=========================================\r\n");
}

void uart_SendEnvironmentDataWithTime(float power, const char *light, float temp, uint8_t humidity, uint8_t hour, uint8_t minute, uint8_t second)
{
    uart_Rs232SendString((uint8_t *)"\r\n===== Environment Monitoring System =====\r\n");

    // Hiển thị thời gian
    uart_Rs232SendString((uint8_t *)"Time: ");
    sprintf((void *)msg, "%02d:%02d:%02d", hour, minute, second);
    uart_Rs232SendString(msg);
    uart_Rs232SendString((uint8_t *)"\r\n");

    // Hiển thị công suất
    uart_Rs232SendString((uint8_t *)"Power: ");
    uart_SendFloatValue(power, 2);
    uart_Rs232SendString((uint8_t *)" mW\r\n");

    // Hiển thị ánh sáng
    uart_Rs232SendString((uint8_t *)"Light: ");
    uart_Rs232SendString((uint8_t *)light);
    uart_Rs232SendString((uint8_t *)"\r\n");

    // Hiển thị nhiệt độ
    uart_Rs232SendString((uint8_t *)"Temperature: ");
    uart_SendFloatValue(temp, 2);
    uart_Rs232SendString((uint8_t *)" C\r\n");

    // Hiển thị độ ẩm
    uart_Rs232SendString((uint8_t *)"Humidity: ");
    sprintf((void *)msg, "%d", humidity);
    uart_Rs232SendString(msg);
    uart_Rs232SendString((uint8_t *)" %\r\n");

    uart_Rs232SendString((uint8_t *)"=========================================\r\n");
}

void uart_SendAlarmMessage(uint8_t humidity)
{
    uart_Rs232SendString((uint8_t *)"\r\n*** ALARM! Humidity is too high: ");
    sprintf((void *)msg, "%d", humidity);
    uart_Rs232SendString(msg);
    uart_Rs232SendString((uint8_t *)" % ***\r\n");
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        // rs232 isr
        // can be modified
        HAL_UART_Transmit(&huart1, &receive_buffer1, 1, 10);

        // turn on the receice interrupt
        HAL_UART_Receive_IT(&huart1, &receive_buffer1, 1);
    }
}
