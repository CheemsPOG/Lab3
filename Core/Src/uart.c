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

uint8_t receive_buffer2;
uint8_t check_esp = 0;
uint8_t light_statu;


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
    /* Enable RX interrupt on USART1 (RS232) */
    HAL_UART_Receive_IT(&huart1, &receive_buffer1, 1);
    /* Also enable RX interrupt on USART2 (ESP) so incoming bytes from WiFi module are handled */
    HAL_UART_Receive_IT(&huart2, &receive_buffer2, 1);
}

void uart_Rs232SendString(uint8_t *str)
{
    HAL_UART_Transmit(&huart1, str, strlen((char *)str), 10);
}

/* Transmit the given null-terminated string on both USART1 and USART2.
   This ensures external modules (ESP) receive the environment data
   regardless of which STM32 UART pin they are wired to. */
void uart_Rs232SendStringBoth(uint8_t *str)
{
    size_t len = strlen((char *)str);
    if (len == 0) return;
    HAL_UART_Transmit(&huart1, str, len, 10);
    HAL_UART_Transmit(&huart2, str, len, 10);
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

void uart_SendFloat(float value, uint8_t decimals) {
    int int_part = (int)value;
    int frac_part = (int)((value - int_part) * pow(10, decimals));
    sprintf((char*)msg, "%d.%0*d", int_part, decimals, frac_part);
    uart_Rs232SendString(msg);
}

/* Same as uart_SendFloat but send result on both UARTs */
void uart_SendFloatBoth(float value, uint8_t decimals) {
    int int_part = (int)value;
    int frac_part = (int)((value - int_part) * pow(10, decimals));
    sprintf((char*)msg, "%d.%0*d", int_part, decimals, frac_part);
    uart_Rs232SendStringBoth((uint8_t*)msg);
}


void uart_SendEnvironmentDataWithTime(float power, const char *light, float temp, uint8_t humidity, uint8_t hour, uint8_t minute, uint8_t second)
{
    uart_Rs232SendStringBoth((uint8_t*)"P:");
    uart_SendFloatBoth(power, 2);

    uart_Rs232SendStringBoth((uint8_t*)",H:");
    sprintf((char*)msg, "%d", humidity);
    uart_Rs232SendStringBoth(msg);

    uart_Rs232SendStringBoth((uint8_t*)",T:");
    uart_SendFloatBoth(temp, 2);

    uart_Rs232SendStringBoth((uint8_t*)",L:");
    uart_Rs232SendStringBoth((uint8_t*)light);   // in trực tiếp chuỗi ánh sáng
    uart_Rs232SendStringBoth((uint8_t*)"\n");    // xuống dòng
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
        // Optional: echo received byte back for debugging
        HAL_UART_Transmit(&huart1, &receive_buffer1, 1, 10);

        // Re-enable receive interrupt for USART1
        HAL_UART_Receive_IT(&huart1, &receive_buffer1, 1);
    }
    if (huart->Instance == USART2) {
            // esp isr
            if (receive_buffer2 == 'O') {
                check_esp = 1;
            } else if (receive_buffer2 == 'a') {
                light_statu = 0;
            } else if (receive_buffer2 == 'A') {
                light_statu = 1;
            }

            // enable receive again
            HAL_UART_Receive_IT(&huart2, &receive_buffer2, 1);
        }
}
