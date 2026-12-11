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
#include "can.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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
#define CAN_FILTER(x) x
#define CAN_STDID 0
#define CAN_EXTID 1
#define CAN_DATA_TYPE 0
#define CAN_REMOTE_TYPE 1
#define CAN_FIFO_1 1
#define CAN_FIFO_0 0

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/*
 * @brief 配置CAN滤波器
 * @param hcan CAN编号
 * @param filterID 滤波器编号
 * @param frame_type 帧类型（数据帧0，遥控帧1）
 * @param CAN_ID_type CAN ID 类型（标准帧0，扩展帧1）
 * @param ID CAN信号ID
 * @param MaskID 滤波器屏蔽位
 * @param FIFOx FIFO队列
 */
void CAN_ConfigFilter(CAN_HandleTypeDef *hcan, uint32_t filterID,
  uint8_t frame_type, uint8_t CAN_ID_type,uint32_t ID,
  uint32_t MaskID, uint8_t FIFOx) {

  //只处理数据帧
  if (frame_type) return;
  //只处理标准帧
  if (CAN_ID_type) return;

  //构建滤波器结构体
  CAN_FilterTypeDef sFilterConfig;
  //标准帧11位ID，放在高位上。
  sFilterConfig.FilterIdHigh = (ID & 0x7ff)<< 5;
  sFilterConfig.FilterIdLow = 0x0000;
  sFilterConfig.FilterMaskIdHigh = (MaskID & 0x7ff)<< 5;
  sFilterConfig.FilterMaskIdLow = 0x0000;
  sFilterConfig.FilterFIFOAssignment = FIFOx;
  sFilterConfig.FilterBank = (filterID & 0x1f);
  //掩码模式
  sFilterConfig.FilterMode = CAN_FILTERMODE_IDMASK;
  //32位滤波
  sFilterConfig.FilterScale = CAN_FILTERSCALE_32BIT;
  //使能滤波器
  sFilterConfig.FilterActivation = ENABLE;
  //分配filter给从机
  sFilterConfig.SlaveStartFilterBank = 14;

  HAL_CAN_ConfigFilter(hcan, &sFilterConfig);
}

//LED控制. data为三位二进制数，若为1则开，为0则关。
void LED_Control(uint8_t data) {
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, ((data & 4)== 0) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_14, ((data & 2)== 0) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, ((data & 1)== 0) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

//FIFO中断回调
void HAL_CAN_RxFifo1MsgPendingCallback(CAN_HandleTypeDef *hcan){
  CAN_RxHeaderTypeDef rxHeader;
  uint8_t rxData;
  HAL_CAN_GetRxMessage(hcan, CAN_FIFO_1, &rxHeader, &rxData);
  LED_Control(rxData);
}

//发送信息
/*
 * @brief 通过CAN发送信息
 * @param hcan CAN编号
 * @param txData 发送数据
 * @param txMailBox 存储txData的MailBox
 * @param Length 数据长度
 */
HAL_StatusTypeDef CAN_Send_Data(CAN_HandleTypeDef *hcan,uint32_t ID,
  uint8_t txData[],uint8_t length) {
  CAN_TxHeaderTypeDef txHeader = {0};
  uint32_t txMailbox;

  txHeader.StdId = ID;
  txHeader.ExtId = 0x0000;
  txHeader.IDE = CAN_ID_STD;
  txHeader.RTR = CAN_RTR_DATA;
  txHeader.DLC = length;

  return HAL_CAN_AddTxMessage(hcan,&txHeader,txData,&txMailbox);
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
  MX_CAN_Init();
  /* USER CODE BEGIN 2 */
  uint8_t txData = 0;
  //配置滤波器
  CAN_ConfigFilter(&hcan,CAN_FILTER(13),
    CAN_DATA_TYPE,CAN_STDID,0x114,
    0x7ff,CAN_FIFO_1);

  //启动CAN
  HAL_CAN_Start(&hcan);
  //使能FIFO1接收
  HAL_CAN_ActivateNotification(&hcan,CAN_IT_RX_FIFO1_MSG_PENDING);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    txData++;
    CAN_Send_Data(&hcan,0x114,&txData,1);
    HAL_Delay(1000);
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
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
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
