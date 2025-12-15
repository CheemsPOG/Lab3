/*
 * uart.h
 *
 *  Created on: Sep 26, 2023
 *      Author: HaHuyen
 */
#ifndef INC_UART_H_
#define INC_UART_H_

#include "usart.h"
#include <stdio.h>
#include "utils.h"

void uart_init_rs232();

void uart_Rs232SendString(uint8_t *str);

void uart_Rs232SendBytes(uint8_t *bytes, uint16_t size);

void uart_Rs232SendNum(uint32_t num);

void uart_Rs232SendNumPercent(uint32_t num);

void uart_SendEnvironmentData(float power, const char *light, float temp, uint8_t humidity);

void uart_SendEnvironmentDataWithTime(float power, const char *light, float temp, uint8_t humidity, uint8_t hour, uint8_t minute, uint8_t second);

void uart_SendAlarmMessage(uint8_t humidity);

#endif /* INC_UART_H_ */
