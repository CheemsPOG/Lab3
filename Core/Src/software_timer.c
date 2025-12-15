/*
 * software_timer.c
 *
 *  Created on: Sep 24, 2023
 *      Author: HaHuyen
 */

#include "software_timer.h"

#define TIMER_CYCLE_2 1

uint16_t flag_timer2 = 0;
uint16_t timer2_counter = 0;
uint16_t timer2_MUL = 0;

uint16_t flag_timer3 = 0;
uint16_t timer3_counter = 0;
uint16_t timer3_MUL = 0;

uint16_t flag_timer4 = 0;
uint16_t timer4_counter = 0;
uint16_t timer4_MUL = 0;

// Biến đếm thời gian hệ thống (giờ:phút:giây) - Bắt đầu từ 09:41:01
uint8_t system_hour = 9;
uint8_t system_minute = 41;
uint8_t system_second = 1;

void timer_init()
{
	HAL_TIM_Base_Start_IT(&htim2);
}

void setTimer2(uint16_t duration)
{
	timer2_MUL = duration / TIMER_CYCLE_2;
	timer2_counter = timer2_MUL;
	flag_timer2 = 0;
}

void setTimer3(uint16_t duration)
{
	timer3_MUL = duration / TIMER_CYCLE_2;
	timer3_counter = timer3_MUL;
	flag_timer3 = 0;
}

void setTimer4(uint16_t duration)
{
	timer4_MUL = duration / TIMER_CYCLE_2;
	timer4_counter = timer4_MUL;
	flag_timer4 = 0;
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if (htim->Instance == TIM2)
	{
		if (timer2_counter > 0)
		{
			timer2_counter--;
			if (timer2_counter == 0)
			{
				flag_timer2 = 1;
				timer2_counter = timer2_MUL;
			}
		}

		if (timer3_counter > 0)
		{
			timer3_counter--;
			if (timer3_counter == 0)
			{
				flag_timer3 = 1;
				timer3_counter = timer3_MUL;

				// Tăng thời gian hệ thống mỗi giây
				system_second++;
				if (system_second >= 60)
				{
					system_second = 0;
					system_minute++;
					if (system_minute >= 60)
					{
						system_minute = 0;
						system_hour++;
						if (system_hour >= 24)
						{
							system_hour = 0;
						}
					}
				}

				// Cập nhật LED 7 đoạn hiển thị thời gian (MM:SS)
				led7_SetDigit(system_minute / 10, 0, 0);
				led7_SetDigit(system_minute % 10, 1, 0);
				led7_SetDigit(system_second / 10, 2, 0);
				led7_SetDigit(system_second % 10, 3, 0);
				led7_SetColon(1);
			}
		}

		if (timer4_counter > 0)
		{
			timer4_counter--;
			if (timer4_counter == 0)
			{
				flag_timer4 = 1;
				timer4_counter = timer4_MUL;
			}
		}

		led7_Scan();
	}
}
