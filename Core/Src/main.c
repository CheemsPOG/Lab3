/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * <h2><center>&copy; Copyright (c) 2023 STMicroelectronics.
 * All rights reserved.</center></h2>
 *
 * This software component is licensed by ST under BSD 3-Clause license,
 * the "License"; You may not use this file except in compliance with the
 * License. You may obtain a copy of the License at:
 *                        opensource.org/licenses/BSD-3-Clause
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "dma.h"
#include "i2c.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "fsmc.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "software_timer.h"
#include "led_7seg.h"
#include "button.h"
#include "lcd.h"
#include "picture.h"
#include "ds3231.h"
#include "sensor.h"
#include "buzzer.h"
#include "uart.h"
#include "light_control.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define POWER_GRAPH_MAX_POINTS 20
#define POWER_GRAPH_LEFT 10
#define POWER_GRAPH_TOP 180
#define POWER_GRAPH_WIDTH 220
#define POWER_GRAPH_HEIGHT 50
#define POWER_GRAPH_COLOR GREEN
#define POWER_GRAPH_BORDER_COLOR CYAN
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
float power_samples[POWER_GRAPH_MAX_POINTS];
uint8_t power_sample_count = 0;
uint8_t power_sample_second_counter = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void system_init();
void test_LedDebug();
void test_Buzzer();
void test_Adc();
void powerGraph_AddSample(float value);
void powerGraph_Draw(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM2_Init();
  MX_SPI1_Init();
  MX_FSMC_Init();
  MX_I2C1_Init();
  MX_TIM13_Init();
  MX_DMA_Init();
  MX_ADC1_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
  system_init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  lcd_Clear(BLACK);
  powerGraph_Draw();
  while (1)
  {
    while (!flag_timer2)
      ;
    flag_timer2 = 0;
    button_Scan();
    test_LedDebug();
    test_Adc();
    test_Buzzer();

//     Gửi dữ liệu môi trư�?ng qua UART mỗi 1s
    if (flag_timer3)
    {
      flag_timer3 = 0;
      uart_SendEnvironmentDataWithTime(
          sensor_GetPower(),
          sensor_GetLightStatus(),
          sensor_GetTemperature(),
          sensor_GetHumidity(),
          system_hour,
          system_minute,
          system_second);

      power_sample_second_counter++;
      if (power_sample_second_counter >= 15)
      {
        power_sample_second_counter = 0;
        powerGraph_AddSample(sensor_GetPower());
      }
    }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV4;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void system_init()
{
  timer_init();
  button_init();
  lcd_init();
  sensor_init();
  buzzer_init();
  uart_init_rs232();
  led7_init();
  setTimer2(50);   // Timer cho LED debug và đ�?c ADC (50ms)
  setTimer3(1000); // Timer cho UART và đếm th�?i gian (1s)
  setTimer4(1000); // Timer cho Buzzer alarm (1s)
}

uint8_t count_led_debug = 0;

void test_LedDebug()
{
  count_led_debug = (count_led_debug + 1) % 20;
  if (count_led_debug == 0)
  {
    HAL_GPIO_TogglePin(DEBUG_LED_GPIO_Port, DEBUG_LED_Pin);
  }
}

uint8_t isButtonUp()
{
  if (button_count[3] == 1)
    return 1;
  else
    return 0;
}

uint8_t isButtonDown()
{
  if (button_count[7] == 1)
    return 1;
  else
    return 0;
}

uint8_t isButtonRight()
{
  if (button_count[11] == 1)
    return 1;
  else
    return 0;
}

uint8_t count_adc = 0;

void test_Adc()
{
  count_adc = (count_adc + 1) % 20;
  if (count_adc == 0)
  {
    sensor_Read();

    // Hiển thị tiêu đ�?
    lcd_ShowStr(10, 10, "Environment Monitor", YELLOW, BLACK, 16, 0);

    // Hiển thị gi�? hiện tại (HH:MM:SS) - đẩy lên cao hơn
    lcd_ShowStr(10, 150, "Time:", CYAN, BLACK, 16, 0);
    lcd_ShowIntNum(70, 150, system_hour, 2, WHITE, BLACK, 16);
    lcd_ShowStr(95, 150, ":", CYAN, BLACK, 16, 0);
    lcd_ShowIntNum(105, 150, system_minute, 2, WHITE, BLACK, 16);
    lcd_ShowStr(130, 150, ":", CYAN, BLACK, 16, 0);
    lcd_ShowIntNum(140, 150, system_second, 2, WHITE, BLACK, 16);

    // Hiển thị công suất
    lcd_ShowStr(10, 40, "Power:", GREEN, BLACK, 16, 0);
    lcd_ShowFloatNum(100, 40, sensor_GetPower(), 4, WHITE, BLACK, 16);
    lcd_ShowStr(180, 40, "mW", GREEN, BLACK, 16, 0);

    // Hiển thị ánh sáng
    lcd_ShowStr(10, 65, "Light:", GREEN, BLACK, 16, 0);
    lcd_ShowStr(100, 65, (char *)sensor_GetLightStatus(), WHITE, BLACK, 16, 0);
    lcd_ShowStr(180, 65, "    ", BLACK, BLACK, 16, 0); // Xóa phần thừa

    // Hiển thị nhiệt độ
    lcd_ShowStr(10, 90, "Temp:", GREEN, BLACK, 16, 0);
    lcd_ShowFloatNum(100, 90, sensor_GetTemperature(), 4, WHITE, BLACK, 16);
    lcd_ShowStr(180, 90, "C", GREEN, BLACK, 16, 0);

    // Hiển thị độ ẩm (dịch lên để tránh đụng biểu đồ)
    uint8_t humidity = sensor_GetHumidity();
    lcd_ShowStr(10, 110, "Humidity:", GREEN, BLACK, 16, 0);
    lcd_ShowIntNum(110, 110, humidity, 3, WHITE, BLACK, 16);
    lcd_ShowStr(150, 110, " %", GREEN, BLACK, 16, 0);

    // Cảnh báo nếu độ ẩm > 70%
    if (humidity > 70)
    {
      lcd_ShowStr(10, 130, "!!! HIGH HUMIDITY !!!", RED, BLACK, 16, 0);
    }
    else
    {
      lcd_ShowStr(10, 130, "                      ", BLACK, BLACK, 16, 0);
    }
  }
}

void test_Buzzer()
{
  uint8_t humidity = sensor_GetHumidity();

  // Nếu độ ẩm > 70%, bật buzzer mỗi 1s
  if (humidity > 70)
  {
    if (flag_timer4)
    {
      flag_timer4 = 0;
      // Bật buzzer trong 200ms
      buzzer_SetVolume(50);
      HAL_Delay(200);
      buzzer_SetVolume(0);

      // Gửi cảnh báo qua UART
      uart_SendAlarmMessage(humidity);
    }
  }
  else
  {
    // Tắt buzzer khi độ ẩm bình thư�?ng
    buzzer_SetVolume(0);
  }

  // Có thể đi�?u khiển thủ công bằng nút nhấn
  if (isButtonUp())
  {
    buzzer_SetVolume(50);
  }

  if (isButtonDown())
  {
    buzzer_SetVolume(0);
  }

  if (isButtonRight())
  {
    buzzer_SetVolume(25);
  }
}

void powerGraph_AddSample(float value)
{
  if (power_sample_count < POWER_GRAPH_MAX_POINTS)
  {
    power_samples[power_sample_count++] = value;
  }
  else
  {
    for (uint8_t i = 0; i < POWER_GRAPH_MAX_POINTS - 1; i++)
    {
      power_samples[i] = power_samples[i + 1];
    }
    power_samples[POWER_GRAPH_MAX_POINTS - 1] = value;
  }

  powerGraph_Draw();
}

void powerGraph_Draw(void)
{
  // Nhãn biểu đồ
  lcd_ShowStr(POWER_GRAPH_LEFT, POWER_GRAPH_TOP - 16, "Power trend (15s)", CYAN, BLACK, 16, 0);

  // Xóa khu vực biểu đồ trước khi vẽ lại
  lcd_Fill(POWER_GRAPH_LEFT,
           POWER_GRAPH_TOP,
           POWER_GRAPH_LEFT + POWER_GRAPH_WIDTH,
           POWER_GRAPH_TOP + POWER_GRAPH_HEIGHT,
           BLACK);

  // Vi�?n biểu đồ
  lcd_DrawRectangle(POWER_GRAPH_LEFT,
                    POWER_GRAPH_TOP,
                    POWER_GRAPH_LEFT + POWER_GRAPH_WIDTH,
                    POWER_GRAPH_TOP + POWER_GRAPH_HEIGHT,
                    POWER_GRAPH_BORDER_COLOR);

  // Khu vực hiển thị giá trị trục Y (bên phải biểu đồ)
  lcd_Fill(POWER_GRAPH_LEFT + POWER_GRAPH_WIDTH + 1,
           POWER_GRAPH_TOP - 4,
           POWER_GRAPH_LEFT + POWER_GRAPH_WIDTH + 70,
           POWER_GRAPH_TOP + POWER_GRAPH_HEIGHT + 12,
           BLACK);

  // Vẽ các vạch chia cơ bản trên trục Y
  uint16_t y_top_tick = POWER_GRAPH_TOP + 1;
  uint16_t y_mid_tick = POWER_GRAPH_TOP + (POWER_GRAPH_HEIGHT / 2);
  uint16_t y_bottom_tick = POWER_GRAPH_TOP + POWER_GRAPH_HEIGHT - 1;
  lcd_DrawLine(POWER_GRAPH_LEFT - 3, y_top_tick, POWER_GRAPH_LEFT, y_top_tick, POWER_GRAPH_BORDER_COLOR);
  lcd_DrawLine(POWER_GRAPH_LEFT - 3, y_mid_tick, POWER_GRAPH_LEFT, y_mid_tick, POWER_GRAPH_BORDER_COLOR);
  lcd_DrawLine(POWER_GRAPH_LEFT - 3, y_bottom_tick, POWER_GRAPH_LEFT, y_bottom_tick, POWER_GRAPH_BORDER_COLOR);

  if (power_sample_count == 0)
  {
    lcd_ShowStr(POWER_GRAPH_LEFT + 20,
                POWER_GRAPH_TOP + (POWER_GRAPH_HEIGHT / 2) - 8,
                "Waiting samples...",
                GRAY,
                BLACK,
                16,
                0);
    return;
  }

  float min_value = power_samples[0];
  float max_value = power_samples[0];

  for (uint8_t i = 1; i < power_sample_count; i++)
  {
    if (power_samples[i] < min_value)
      min_value = power_samples[i];
    if (power_samples[i] > max_value)
      max_value = power_samples[i];
  }

  float span = max_value - min_value;
  if (span < 0.01f)
  {
    span = 0.01f;
  }

  uint16_t axis_label_x = POWER_GRAPH_LEFT + POWER_GRAPH_WIDTH + 5;
  uint16_t max_label = (uint16_t)(max_value + 0.5f);
  uint16_t min_label = (uint16_t)(min_value + 0.5f);
  uint16_t mid_label = (uint16_t)(((max_value + min_value) / 2.0f) + 0.5f);

  lcd_ShowIntNum(axis_label_x, POWER_GRAPH_TOP - 4, max_label, 4, YELLOW, BLACK, 16);
  lcd_ShowIntNum(axis_label_x, POWER_GRAPH_TOP + (POWER_GRAPH_HEIGHT / 2) - 8, mid_label, 4, GRAY, BLACK, 16);
  lcd_ShowIntNum(axis_label_x, POWER_GRAPH_TOP + POWER_GRAPH_HEIGHT - 12, min_label, 4, YELLOW, BLACK, 16);

  uint16_t prev_x = 0;
  uint16_t prev_y = 0;

  for (uint8_t i = 0; i < power_sample_count; i++)
  {
    uint16_t current_x;
    if (power_sample_count == 1)
    {
      current_x = POWER_GRAPH_LEFT + 1;
    }
    else
    {
      current_x = POWER_GRAPH_LEFT + 1 + ((POWER_GRAPH_WIDTH - 2) * i) / (power_sample_count - 1);
    }

    float normalized = (power_samples[i] - min_value) / span;
    if (normalized > 1.0f)
      normalized = 1.0f;
    if (normalized < 0.0f)
      normalized = 0.0f;

    uint16_t current_y = POWER_GRAPH_TOP + POWER_GRAPH_HEIGHT - 2 - (uint16_t)(normalized * (POWER_GRAPH_HEIGHT - 2));
    if (current_y < POWER_GRAPH_TOP + 1)
    {
      current_y = POWER_GRAPH_TOP + 1;
    }

    if (i > 0)
    {
      lcd_DrawLine(prev_x, prev_y, current_x, current_y, POWER_GRAPH_COLOR);
    }

    lcd_DrawPoint(current_x, current_y, RED);
    prev_x = current_x;
    prev_y = current_y;
  }
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
