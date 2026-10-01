/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "spi.h"
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "GUI_DEV/GUI_Paint.h"
#include "Fonts/fonts.h"
#include "image/image.h"
#include "example/LCD_Test.h"
#include "LCD_1in47.h"
#include "Config/DEV_Config.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t auto_process = 0;
uint32_t last_interrupt_time = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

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
  MX_TIM1_Init();
  MX_SPI1_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_TIM5_Init();
  /* USER CODE BEGIN 2 */
  //LCD
  LCD_1IN47_Init(VERTICAL);
  LCD_Update();//display 1 frame

  HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL);
  __HAL_TIM_SET_COUNTER(&htim2, ENCODER_DEFAULT);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
  HAL_TIM_Base_Start_IT(&htim4);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  if(auto_process)
	  {
		  DEV_Auto_Process();
		  auto_process = 0;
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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 12;
  RCC_OscInitStruct.PLL.PLLN = 96;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  uint32_t current_time = HAL_GetTick();
  if(current_time - last_interrupt_time > hcamera.debounce_delay)
  {
    if(GPIO_Pin == BUTTON_Pin)
    {
      switch(menu_select)
      {
      case MAIN_MENU:
        menu_select = hcamera.menu_pointer;
        hcamera.menu_pointer = 1;
        break;//MAIN_MENU
      case MANUAL_MENU:
    	hcamera.menu_pointer = 1;
        break;//MANUAL_MENU

      case AUTO_MENU:
        switch(auto_select)
        {
        case BEGINNING:
          hcamera.beginning = hcamera.position;
          auto_select = ENDPOINT;
          break;//BEGINNING

        case ENDPOINT:
          hcamera.endpoint = hcamera.position;
          auto_select = PHOTO_COUNT;
          break;//ENDPOINT

        case PHOTO_COUNT:
          __HAL_TIM_SET_COUNTER(&htim2, ENCODER_DEFAULT);
          auto_select = START;
          break;//PHOTO_COUNT

        case START:
          //start the process here
          auto_process = 1;
          auto_select = ABORT;
          break;//START

        case ABORT:
          //stop the process here and start over
          DEV_StopPWM();
          auto_process = 0;
          hcamera.photo_count = 0;
          hcamera.photo_progress = 0;
          auto_select = BEGINNING;
        }
        break;//AUTO_MENU

      case SETTINGS_MENU:
    	  if(settings_select == NOTHING)
    		  settings_select = hcamera.menu_pointer;
        break;//SETTINGS_MENU

      case PROCESS_MENU:

        break;//PROCESS_MENU
      }

    }
    //UP button pressed
    if(GPIO_Pin == DOWN_BUTTON_Pin)
    {
    	if(settings_select == NOTHING)
    		hcamera.menu_pointer++;
    }
    //DOWN button pressed
    if((GPIO_Pin == UP_BUTTON_Pin) && (hcamera.menu_pointer > 1))
    {
    	if(settings_select == NOTHING)
    		hcamera.menu_pointer--;
    }

    //RET button
    if(GPIO_Pin == RET_BUTTON_Pin)
    {
      switch(menu_select)
      {
      case MAIN_MENU:
    	  hcamera.menu_pointer = 1;
        break;//MAIN_MENU
      case MANUAL_MENU:
        menu_select = MAIN_MENU;
        hcamera.menu_pointer = 1;
        break;//MANUAL_MENU

      case AUTO_MENU:
        if(auto_select != BEGINNING)
        {
            DEV_StopPWM();
            auto_process = 0;
            hcamera.photo_count = 0;
            hcamera.photo_progress = 0;
            auto_select = BEGINNING;
        }
        else
        {
          menu_select = MAIN_MENU;
          hcamera.menu_pointer = 1;
        }
        break;//AUTO_MENU

      case SETTINGS_MENU:
    	if(settings_select == NOTHING)
    	{
    		menu_select = MAIN_MENU;
			hcamera.menu_pointer = 1;
    	}
    	else
    		settings_select = NOTHING;
        break;//SETTINGS_MENU

      case PROCESS_MENU:
        menu_select = AUTO_MENU;
        hcamera.menu_pointer = 1;
        break;//PROCESS_MENU
      }

      DEV_StopPWM();
    }
    last_interrupt_time = current_time;
  }
  LCD_Update();
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM4)//Check encoder @20Hz
	{
		encoder.value = __HAL_TIM_GET_COUNTER(&htim2);
		if(menu_select == AUTO_MENU && auto_select == PHOTO_COUNT)
		{
			if(encoder.value >= ENCODER_DEFAULT)
			{
				if(encoder.previous_value != encoder.value)
				{
					hcamera.photo_count = (encoder.value - ENCODER_DEFAULT) / 2;
					encoder.previous_value = encoder.value;
					LCD_Update();
				}
			}
			else
				__HAL_TIM_SET_COUNTER(&htim2, ENCODER_DEFAULT);
		}
		else if(menu_select == SETTINGS_MENU)
		{
			if(encoder.value >= (ENCODER_DEFAULT + 2) || encoder.value <= (ENCODER_DEFAULT - 2))
			{
				if(encoder.value >= (ENCODER_DEFAULT + 2)) //Counting both pulses up and down. Take action after full step - 4 pulses
				{
					switch(settings_select)
					{
					case NOTHING:
						break;//NOTHING
					case MOVE_DELAY:
						hcamera.move_delay += 100;
						break;//MOVE_DELAY
					case EXP_DELAY:
						hcamera.exp_delay += 100;
						break;//EXP_DELAY
					case STEPS_MM:
						hcamera.steps_per_mm += 100;
						break;//STEPS_MM
					case DEBOUNCE_DELAY:
						hcamera.debounce_delay += 10;
						break;//DEBOUNCE_DELAY
					}
				}
				else if(encoder.value <= (ENCODER_DEFAULT - 2))
				{
					switch(settings_select)
					{
					case NOTHING:
						break;//NOTHING
					case MOVE_DELAY:
						if(hcamera.move_delay >= 100)
							hcamera.move_delay -= 100;
						break;//MOVE_DELAY
					case EXP_DELAY:
						if(hcamera.exp_delay >= 100)
							hcamera.exp_delay -= 100;
						break;//EXP_DELAY
					case STEPS_MM:
						if(hcamera.steps_per_mm >= 100)
							hcamera.steps_per_mm -= 100;
						break;//STEPS_MM
					case DEBOUNCE_DELAY:
						if(hcamera.debounce_delay >= 10)
							hcamera.debounce_delay -= 10;
						break;//DEBOUNCE_DELAY
					}
				}
				LCD_Update();
				__HAL_TIM_SET_COUNTER(&htim2, ENCODER_DEFAULT);
			}
		}
		else
		{
			if(encoder.value >= (ENCODER_DEFAULT + 2) || encoder.value <= (ENCODER_DEFAULT - 2))
			{

				if(encoder.value >= (ENCODER_DEFAULT + 2)) //Counting both pulses up and down. Take action after full step - 4 pulses
				{
					hcamera.direction = 1;
				}
				else if(encoder.value <= (ENCODER_DEFAULT - 2))
				{
					hcamera.direction = -1;
				}
				DEV_JogConfig();
				LCD_Update();
				__HAL_TIM_SET_COUNTER(&htim2, ENCODER_DEFAULT);
			}
		}
	}

	if(htim->Instance == TIM5)//Accelerate/Decelerate stepper motor @1kHz
	{

		uint32_t period;
		period = htim1.Instance->ARR;
		if(hcamera.accelerate)
		{
			if(period > PWM_PERIOD_MIN)
			{
				period--;
				htim1.Instance->ARR = period;
				htim1.Instance->CCR1 = period/2;
			}
		}
		else
		{
			if(period < PWM_PERIOD_DEFAULT)
			{
				period++;
				htim1.Instance->ARR = period;
				htim1.Instance->CCR1 = period/2;
			}
		}
	}
}

void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
	if(abs(abs(hcamera.step_progress) - abs(hcamera.step_count)) < PWM_PULSE_TO_FULL_SPEED)//
		hcamera.accelerate = 0;
	else
		hcamera.accelerate = 1;

	uint32_t period;
	period = htim1.Instance->ARR;
	if(hcamera.accelerate)
	{
		if(period > PWM_PERIOD_MIN)
		{
			period *= 0.99784;
			htim1.Instance->ARR = period;
			htim1.Instance->CCR1 = period/2;
		}
	}
	else
	{
		if(period < PWM_PERIOD_DEFAULT)
		{
			period *= 1.00215;
			htim1.Instance->ARR = period;
			htim1.Instance->CCR1 = period/2;
		}
	}

	if(hcamera.step_count > hcamera.step_progress)
		hcamera.step_progress++;
	else if(hcamera.step_count < hcamera.step_progress)
		hcamera.step_progress--;
	else
		DEV_StopPWM();

	//hcamera.position = hcamera.step_progress * STEP_DISTANCE;
	//hcamera.step_progress++;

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
#ifdef USE_FULL_ASSERT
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
