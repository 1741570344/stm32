/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2024 STMicroelectronics.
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
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "xianshispi.h"
#include "ds18b20.h"
#include "gizwits_product.h"
#include "gizwits_protocol.h"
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

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

#define led(a)  if(a){HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_SET);}\
                     else {HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_RESET);}	
#define hot(a)  if(a){HAL_GPIO_WritePin(GPIOC,GPIO_PIN_14,GPIO_PIN_SET);}\
                     else {HAL_GPIO_WritePin(GPIOC,GPIO_PIN_14,GPIO_PIN_RESET);}										 
#define k1 HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_12)	
#define k2 HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_13)	
#define k3 HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_14)
#define k4 HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_15)
										 
#define red HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_8)													 

uint8_t disinfect_bit;									 
uint8_t mode,bz;										 
uint8_t temp;
uint8_t temp_set;									 
										 
uint8_t wifi_flag;		

uint8_t rx_dat[20];											 
										 
extern void gizTimerMs(void);											 							 

int fputc(int ch, FILE *f)
{
		/* 发送一个字节数据到USART1 */
//		send2((uint8_t) ch);
		
		/* 等待发送完毕 */
		//while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);		
	
		return (ch);
}	
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM3)
	{
		gizTimerMs();
	}
	if(htim->Instance == TIM4)
	{
		temp=caozuo();
	}
}	

void key()
{
	if(k1==0&&bz==0)
	{
		bz=1;
		mode=!mode;
		currentDataPoint.valuemode=mode;
		OLED_Clear();
	}	
	if(k2==0&&bz==0)
	{
		bz=1;
		if(mode==0)
		{
			temp_set++;
			currentDataPoint.valuetemp_set=temp_set;
		}
		if(mode==1)
		{
			disinfect_bit=1;
			currentDataPoint.valuestart=disinfect_bit;
		}
	}
	if(k3==0&&bz==0)
	{
		bz=1;
		if(mode==0)
		{
			temp_set--;
			currentDataPoint.valuetemp_set=temp_set;
		}
		if(mode==1)
		{
			disinfect_bit=0;
			currentDataPoint.valuestart=disinfect_bit;
		}
	}
	if(k4==0&&bz==0)
	{
		bz=1;
		gizwitsSetMode(WIFI_AIRLINK_MODE);
	}
	if(k1==1&&k2==1&&k3==1&&k4==1)
	{
		bz=0;
	}
}

void shangbao()
{
	if(wifi_flag==1)
	{
		currentDataPoint.valuetemp = temp;	
		currentDataPoint.valuered = !red;
	}
}	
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
  MX_USART1_UART_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
	memset((uint8_t*)&currentDataPoint, 0, sizeof(dataPoint_t));
	gizwitsInit();
	HAL_TIM_Base_Start_IT(&htim3);
	HAL_TIM_Base_Start_IT(&htim4);
	__HAL_UART_ENABLE_IT(&huart1,UART_IT_RXNE);
	OLED_Init();
	temp_set=30;
	currentDataPoint.valuetemp_set=temp_set;
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
		key();
		HAL_UART_Receive_IT(&huart2,rx_dat,1);
		if(mode==0)
		{
			OLED_ShowString(0,0,"Auto",1);
			
			OLED_ShowString(0,2,"Temp:",1);
			OLED_ShowNum(8*5,2,temp,2,1);
			OLED_ShowString(8*7,2,"'C",1);
			
			OLED_ShowString(0,4,"Set:",1);
			OLED_ShowNum(8*4,4,temp_set,2,1);
			OLED_ShowString(8*6,4,"'C",1);
			
			if(red==0)
			{
				OLED_ShowString(0,6,"SomeThing!!!",1);
			}
			if(red==1)
			{
				OLED_ShowString(0,6,"NoThing     ",1);
			}
			disinfect_bit=!red;
			currentDataPoint.valuestart=disinfect_bit;
		}
		if(mode==1)
		{
			OLED_ShowString(0,0,"Hand",1);
			
			OLED_ShowString(0,2,"Temp:",1);
			OLED_ShowNum(8*5,2,temp,2,1);
			OLED_ShowString(8*7,2,"'C",1);
			
			OLED_ShowString(0,4,"Set:",1);
			OLED_ShowNum(8*4,4,temp_set,2,1);
			OLED_ShowString(8*6,4,"'C",1);
			
			if(red==0)
			{
				OLED_ShowString(0,6,"SomeThing!!!",1);
			}
			if(red==1)
			{
				OLED_ShowString(0,6,"NoThing     ",1);
			}
			if(rx_dat[0]==0x01)
			{
				disinfect_bit=1;
				currentDataPoint.valuestart=disinfect_bit;
				rx_dat[0]=0;
			}
			if(rx_dat[0]==0x02)
			{
				disinfect_bit=0;
				currentDataPoint.valuestart=disinfect_bit;
				rx_dat[0]=0;
			}
		}
		
		if(disinfect_bit==1)
		{
			led(0);
			if(temp<temp_set)
			{
				hot(1);
			}
			else
			{
				hot(0);	
			}
		}
		else
		{
			led(1);
			hot(0);
		}
		shangbao();
		gizwitsHandle((dataPoint_t *)&currentDataPoint);	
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

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI_DIV2;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL16;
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

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */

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
     tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
