/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "usb_device.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "Compile_Data.h"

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
IWDG_HandleTypeDef hiwdg;

TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

#define Well_Type       1
#define Stand_Type      2

uint8_t System_Mode = Stand_Type;

uint8_t Uart_rx2_buf[rx2_buf_len] ;
uint8_t Uart_rx2_buf_tmp[3] ;
int rx2_State ;
int rx2_buf_count;
int rx2_buf_count_tmp;
int rx2_Receive_complete;

uint8_t Uart_tx_buf[tx_buf_len] ;

uint8_t RY_Status[8] ;
uint8_t Pump_ps_Status[8] ;
uint8_t Pump_ck_Status[8] ;
uint8_t Pump_err_Status[8] ;

uint8_t MCC_R_Address_tmp[4] ;
uint8_t MCC_R_Address[1] ;

#define RY_Status_Avr_Num 100
uint8_t RY_Status_Avr[8][RY_Status_Avr_Num];
uint8_t RY_Status_Avr_Val[8];

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM1_Init(void);
static void MX_TIM2_Init(void);
static void MX_TIM3_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_IWDG_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

///////////////Start timer interrupt operation function///////////////////

void HAL_TIM_OC_DelayElapsedCallback(TIM_HandleTypeDef *htim)
{
  if(htim->Instance == TIM1){
	  HAL_IWDG_Refresh(&hiwdg);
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
  MX_TIM1_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_USART2_UART_Init();
  MX_USB_DEVICE_Init();
  MX_IWDG_Init();
  /* USER CODE BEGIN 2 */

  /* huart2 RX Interrupt  Enable */
  /* Process Unlocked */
  __HAL_UNLOCK(&huart2);
  /* Enable the UART Parity Error Interrupt */
  __HAL_UART_ENABLE_IT(&huart2, UART_IT_PE);
  /* Enable the UART Error Interrupt: (Frame error, noise error, overrun error) */
  __HAL_UART_ENABLE_IT(&huart2, UART_IT_ERR);
  /* Enable the UART Data Register not empty Interrupt */
  __HAL_UART_ENABLE_IT(&huart2, UART_IT_RXNE);

  HAL_TIM_OC_Start_IT(&htim1,TIM_CHANNEL_1);
  //HAL_TIM_OC_Start_IT(&htim2,TIM_CHANNEL_1);
  //HAL_TIM_OC_Start_IT(&htim3,TIM_CHANNEL_1);

  MCC_R_Address_tmp[0] =  ~(HAL_GPIO_ReadPin(ADDR_DIP0_GPIO_Port, ADDR_DIP0_Pin)) & 0x01;
  MCC_R_Address_tmp[1] =  ~(HAL_GPIO_ReadPin(ADDR_DIP1_GPIO_Port, ADDR_DIP1_Pin)) & 0x01;
  MCC_R_Address_tmp[2] =  ~(HAL_GPIO_ReadPin(ADDR_DIP2_GPIO_Port, ADDR_DIP2_Pin)) & 0x01;

  MCC_R_Address[0] = ((MCC_R_Address_tmp[2] << 2)|(MCC_R_Address_tmp[1] << 1)|(MCC_R_Address_tmp[0] << 0));

  //MCC_R_Address[0] = 1;

  if(System_Mode == Well_Type){
    Well_GPIO_Set();
    MCC_R_Address[0] = 1;
  }
  else if(System_Mode == Stand_Type){

    if(MCC_R_Address[0] == 0){

      PUMP1_ON();
      HAL_Delay(200);
      PUMP2_ON();
      HAL_Delay(200);
      PUMP3_ON();
      HAL_Delay(200);
      PUMP4_ON();
      HAL_Delay(200);
      PUMP5_ON();
      HAL_Delay(200);
      PUMP6_ON();
      HAL_Delay(200);
      PUMP7_ON();
      HAL_Delay(200);

      HAL_Delay(1000);
      PUMP1_OFF();
      HAL_Delay(200);
      PUMP2_OFF();
      HAL_Delay(200);
      PUMP3_OFF();
      HAL_Delay(200);
      PUMP4_OFF();
      HAL_Delay(200);
      PUMP5_OFF();
      HAL_Delay(200);
      PUMP6_OFF();
      HAL_Delay(200);
      PUMP7_OFF();
      HAL_Delay(200);
    }
  }



    for(int i=0;i<8;i++){
      RY_Status[i] = 0;
      Pump_ps_Status[i] = 0;
      Pump_ck_Status[i] = 0;
      Pump_err_Status[i] = 0;
    }


    Compile_Date();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */


	  /* Enable the UART Error Interrupt: (Frame error, noise error, overrun error) */
	  __HAL_UART_ENABLE_IT(&huart2, UART_IT_ERR);
	  /* Enable the UART Data Register not empty Interrupt */
	  __HAL_UART_ENABLE_IT(&huart2, UART_IT_RXNE);

	    //Set_Relay();
	    Set_Relay_Avr();
	    Read_Pump_Ps();
	    Read_Pump_Ck();
	    Read_Pump_Err();
	    if(rx2_Receive_complete == 1){
	      SW_Com();
	    }
	    HAL_Delay(1);
	    /*
	    Read_Pump_Ps();
	    if(rx2_Receive_complete == 1){
	      SW_Com();
	    }
	    Read_Pump_Ck();
	    if(rx2_Receive_complete == 1){
	      SW_Com();
	    }

	    Read_Pump_Err();

	    if(rx2_Receive_complete == 1){
	      SW_Com();
	    }
	    */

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
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI48|RCC_OSCILLATORTYPE_LSI
                              |RCC_OSCILLATORTYPE_MSI;
  RCC_OscInitStruct.HSI48State = RCC_HSI48_ON;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.MSIState = RCC_MSI_ON;
  RCC_OscInitStruct.MSICalibrationValue = 0;
  RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_6;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_MSI;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 40;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief IWDG Initialization Function
  * @param None
  * @retval None
  */
static void MX_IWDG_Init(void)
{

  /* USER CODE BEGIN IWDG_Init 0 */

  /* USER CODE END IWDG_Init 0 */

  /* USER CODE BEGIN IWDG_Init 1 */

  /* USER CODE END IWDG_Init 1 */
  hiwdg.Instance = IWDG;
  hiwdg.Init.Prescaler = IWDG_PRESCALER_32;
  hiwdg.Init.Window = 4095;
  hiwdg.Init.Reload = 4095;
  if (HAL_IWDG_Init(&hiwdg) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN IWDG_Init 2 */

  /* USER CODE END IWDG_Init 2 */

}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 8000;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 10000;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_OC_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_TIMING;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_OC_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.BreakFilter = 0;
  sBreakDeadTimeConfig.Break2State = TIM_BREAK2_DISABLE;
  sBreakDeadTimeConfig.Break2Polarity = TIM_BREAK2POLARITY_HIGH;
  sBreakDeadTimeConfig.Break2Filter = 0;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */

}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 8000;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 10000;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_OC_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_TIMING;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_OC_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 8000;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 1000;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_OC_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_TIMING;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_OC_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */
  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, RS485_DE_Pin|RS485_RE_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, PUMP1_AUTO_Pin|PUMP2_AUTO_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, PUMP3_AUTO_Pin|PUMP4_AUTO_Pin|PUMP5_AUTO_Pin|PUMP6_AUTO_Pin
                          |PUMP7_AUTO_Pin|RUN_LED_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : RS485_DE_Pin RS485_RE_Pin */
  GPIO_InitStruct.Pin = RS485_DE_Pin|RS485_RE_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : PUMP1_CHECK_Pin */
  GPIO_InitStruct.Pin = PUMP1_CHECK_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(PUMP1_CHECK_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : PUMP2_CHECK_Pin PUMP3_CHECK_Pin */
  GPIO_InitStruct.Pin = PUMP2_CHECK_Pin|PUMP3_CHECK_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOH, &GPIO_InitStruct);

  /*Configure GPIO pins : PUMP4_CHECK_Pin PUMP5_CHECK_Pin PUMP6_CHECK_Pin */
  GPIO_InitStruct.Pin = PUMP4_CHECK_Pin|PUMP5_CHECK_Pin|PUMP6_CHECK_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : ADDR_DIP2_Pin PUMP4_PS_ERR_Pin PUMP5_PS_ERR_Pin PUMP6_PS_ERR_Pin
                           ADDR_DIP0_Pin */
  GPIO_InitStruct.Pin = ADDR_DIP2_Pin|PUMP4_PS_ERR_Pin|PUMP5_PS_ERR_Pin|PUMP6_PS_ERR_Pin
                          |ADDR_DIP0_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PUMP1_AUTO_Pin PUMP2_AUTO_Pin */
  GPIO_InitStruct.Pin = PUMP1_AUTO_Pin|PUMP2_AUTO_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PUMP3_AUTO_Pin PUMP4_AUTO_Pin PUMP5_AUTO_Pin PUMP6_AUTO_Pin
                           PUMP7_AUTO_Pin RUN_LED_Pin */
  GPIO_InitStruct.Pin = PUMP3_AUTO_Pin|PUMP4_AUTO_Pin|PUMP5_AUTO_Pin|PUMP6_AUTO_Pin
                          |PUMP7_AUTO_Pin|RUN_LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : PUMP1_PS_ERR_Pin PUMP2_PS_ERR_Pin PUMP3_PS_ERR_Pin ADDR_DIP1_Pin
                           PUMP1_PS_Pin PUMP2_PS_Pin PUMP3_PS_Pin PUMP4_PS_Pin
                           PUMP5_PS_Pin PUMP6_PS_Pin */
  GPIO_InitStruct.Pin = PUMP1_PS_ERR_Pin|PUMP2_PS_ERR_Pin|PUMP3_PS_ERR_Pin|ADDR_DIP1_Pin
                          |PUMP1_PS_Pin|PUMP2_PS_Pin|PUMP3_PS_Pin|PUMP4_PS_Pin
                          |PUMP5_PS_Pin|PUMP6_PS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */
  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */


int Uart2_crc = 0;
int Uart_crc = 0;

void SW_Com(void){

  // CRC 체크

  int i;

  // 전송할 중계기 정보를 확인한다.

  Uart2_crc = 0;

  for(i = 0; i <rx2_buf_count_tmp - 5 ; i++){
    Uart2_crc = Uart2_crc ^ Uart_rx2_buf[i+2];
  }

  if(Uart2_crc == Uart_rx2_buf[rx2_buf_count_tmp - 3]){
    //0x51 , 'Q' ,중계기 정보 요청 (UI에서 설정한 값만)

    if(Uart_rx2_buf[4] == 0x52){        // Relay board : '0x52'
      if(Uart_rx2_buf[5] == MCC_R_Address[0]){      // MCC_R_Address[0]
        if(Uart_rx2_buf[3] == 0x51){    // Report request : 'Q' ,'0x51'

          Uart_tx_buf[0] = 0x53;    //S
          Uart_tx_buf[1] = 0x54;    //T
          Uart_tx_buf[2] = 0x44;    //D
          Uart_tx_buf[3] = 0x52;    //R
          Uart_tx_buf[4] = MCC_R_Address[0];    //address
          Uart_tx_buf[5] = 0x0A;    //version 10 -> 1.0
          Uart_tx_buf[6] = 0x00;    //Relay 정보 1 ~8
          Uart_tx_buf[7] = 0x00;    //Pump_ps 정보 1 ~8
          Uart_tx_buf[8] = 0x00;    //Pump_ck 정보 1 ~8
          Uart_tx_buf[9] = 0x00;    //Pump_err 정보 1 ~8
          Uart_tx_buf[10] = 0x00;   //dummy1
          Uart_tx_buf[11] = 0x00;   //dummy2
          Uart_tx_buf[12] = 0x00;   //CRC
          Uart_tx_buf[13] = 0x45;   //E
          Uart_tx_buf[14] = 0x44;   //D

          Uart_tx_buf[6] = (RY_Status[0] << 7)|(RY_Status[1] << 6)|(RY_Status[2] << 5)|
                            (RY_Status[3] << 4)|(RY_Status[4] << 3)|(RY_Status[5] << 2)|(RY_Status[6] << 1);
          Uart_tx_buf[7] = (Pump_ps_Status[0] << 7)|(Pump_ps_Status[1] << 6)|(Pump_ps_Status[2] << 5)|
                            (Pump_ps_Status[3] << 4)|(Pump_ps_Status[4] << 3)|(Pump_ps_Status[5] << 2);
          Uart_tx_buf[8] = (Pump_ck_Status[0] << 7)|(Pump_ck_Status[1] << 6)|(Pump_ck_Status[2] << 5)|
                            (Pump_ck_Status[3] << 4)|(Pump_ck_Status[4] << 3)|(Pump_ck_Status[5] << 2);
          Uart_tx_buf[9] = (Pump_err_Status[0] << 7)|(Pump_err_Status[1] << 6)|(Pump_err_Status[2] << 5)|
                            (Pump_err_Status[3] << 4)|(Pump_err_Status[4] << 3)|(Pump_err_Status[5] << 2);

          Uart_crc = 0;

          for(i = 0; i <tx_buf_len - 5 ; i++){
            Uart_crc = Uart_crc ^ Uart_tx_buf[i+2];
          }
          Uart_tx_buf[tx_buf_len - 3] = Uart_crc;



          HAL_GPIO_WritePin(RS485_DE_GPIO_Port , RS485_DE_Pin , GPIO_PIN_SET);
          HAL_GPIO_WritePin(RS485_RE_GPIO_Port , RS485_RE_Pin , GPIO_PIN_SET);

          HAL_Delay(1);
          if(HAL_UART_Transmit(&huart2, Uart_tx_buf, sizeof(Uart_tx_buf), 1000)!= HAL_OK)
              {
                Error_Handler();
              }



          HAL_GPIO_WritePin(RS485_DE_GPIO_Port , RS485_DE_Pin , GPIO_PIN_RESET);
          HAL_GPIO_WritePin(RS485_RE_GPIO_Port , RS485_RE_Pin , GPIO_PIN_RESET);

        }
        else if(Uart_rx2_buf[3] == 0x53){       //Setting : 'S' '0x53'

          for(i=0;i<8;i++){
            RY_Status[i] = ( Uart_rx2_buf[6] >> (7 - i)) & 0x01;
          }
        }
        else if(Uart_rx2_buf[3] == 0x56){
        	SUB_Com_SW_V();
        }

      }

    }
  }

  rx2_Receive_complete = 0;

}


void PUMP1_ON(void){
	HAL_GPIO_WritePin(PUMP1_AUTO_GPIO_Port, PUMP1_AUTO_Pin, GPIO_PIN_SET);
}
void PUMP1_OFF(void){
	HAL_GPIO_WritePin(PUMP1_AUTO_GPIO_Port, PUMP1_AUTO_Pin, GPIO_PIN_RESET);
}
void PUMP2_ON(void){
	HAL_GPIO_WritePin(PUMP2_AUTO_GPIO_Port, PUMP2_AUTO_Pin, GPIO_PIN_SET);
}
void PUMP2_OFF(void){
	HAL_GPIO_WritePin(PUMP2_AUTO_GPIO_Port, PUMP2_AUTO_Pin, GPIO_PIN_RESET);
}
void PUMP3_ON(void){
	HAL_GPIO_WritePin(PUMP3_AUTO_GPIO_Port, PUMP3_AUTO_Pin, GPIO_PIN_SET);
}
void PUMP3_OFF(void){
	HAL_GPIO_WritePin(PUMP3_AUTO_GPIO_Port, PUMP3_AUTO_Pin, GPIO_PIN_RESET);
}
void PUMP4_ON(void){
	HAL_GPIO_WritePin(PUMP4_AUTO_GPIO_Port, PUMP4_AUTO_Pin, GPIO_PIN_SET);
}
void PUMP4_OFF(void){
	HAL_GPIO_WritePin(PUMP4_AUTO_GPIO_Port, PUMP4_AUTO_Pin, GPIO_PIN_RESET);
}
void PUMP5_ON(void){
	HAL_GPIO_WritePin(PUMP5_AUTO_GPIO_Port, PUMP5_AUTO_Pin, GPIO_PIN_SET);
}
void PUMP5_OFF(void){
	HAL_GPIO_WritePin(PUMP5_AUTO_GPIO_Port, PUMP5_AUTO_Pin, GPIO_PIN_RESET);
}
void PUMP6_ON(void){
	HAL_GPIO_WritePin(PUMP6_AUTO_GPIO_Port, PUMP6_AUTO_Pin, GPIO_PIN_SET);
}
void PUMP6_OFF(void){
	HAL_GPIO_WritePin(PUMP6_AUTO_GPIO_Port, PUMP6_AUTO_Pin, GPIO_PIN_RESET);
}
void PUMP7_ON(void){
	HAL_GPIO_WritePin(PUMP7_AUTO_GPIO_Port, PUMP7_AUTO_Pin, GPIO_PIN_SET);
}
void PUMP7_OFF(void){
	HAL_GPIO_WritePin(PUMP7_AUTO_GPIO_Port, PUMP7_AUTO_Pin, GPIO_PIN_RESET);
}

void Read_Pump_Ps(void){

    if(HAL_GPIO_ReadPin(PUMP1_PS_GPIO_Port, PUMP1_PS_Pin) == GPIO_PIN_RESET){
      Pump_ps_Status[0] = 1;
    }
    else{
      Pump_ps_Status[0] = 0;
    }

    if(HAL_GPIO_ReadPin(PUMP2_PS_GPIO_Port, PUMP2_PS_Pin) == GPIO_PIN_RESET){
      Pump_ps_Status[1] = 1;
    }
    else{
      Pump_ps_Status[1] = 0;
    }

    if(HAL_GPIO_ReadPin(PUMP3_PS_GPIO_Port, PUMP3_PS_Pin) == GPIO_PIN_RESET){
      Pump_ps_Status[2] = 1;
    }
    else{
      Pump_ps_Status[2] = 0;
    }

    if(HAL_GPIO_ReadPin(PUMP4_PS_GPIO_Port, PUMP4_PS_Pin) == GPIO_PIN_RESET){
      Pump_ps_Status[3] = 1;
    }
    else{
      Pump_ps_Status[3] = 0;
    }

    if(HAL_GPIO_ReadPin(PUMP5_PS_GPIO_Port, PUMP5_PS_Pin) == GPIO_PIN_RESET){
      Pump_ps_Status[4] = 1;
    }
    else{
      Pump_ps_Status[4] = 0;
    }
    if(HAL_GPIO_ReadPin(PUMP6_PS_GPIO_Port, PUMP6_PS_Pin) == GPIO_PIN_RESET){
      Pump_ps_Status[5] = 1;
    }
    else{
      Pump_ps_Status[5] = 0;
    }

}

void Read_Pump_Ck(void){

 if(HAL_GPIO_ReadPin(PUMP1_CHECK_GPIO_Port, PUMP1_CHECK_Pin) == GPIO_PIN_RESET){
      Pump_ck_Status[0] = 1;
    }
    else{
      Pump_ck_Status[0] = 0;
    }

    if(HAL_GPIO_ReadPin(PUMP2_CHECK_GPIO_Port, PUMP2_CHECK_Pin) == GPIO_PIN_RESET){
      Pump_ck_Status[1] = 1;
    }
    else{
      Pump_ck_Status[1] = 0;
    }

    if(HAL_GPIO_ReadPin(PUMP3_CHECK_GPIO_Port, PUMP3_CHECK_Pin) == GPIO_PIN_RESET){
      Pump_ck_Status[2] = 1;
    }
    else{
      Pump_ck_Status[2] = 0;
    }

    if(HAL_GPIO_ReadPin(PUMP4_CHECK_GPIO_Port, PUMP4_CHECK_Pin) == GPIO_PIN_RESET){
      Pump_ck_Status[3] = 1;
    }
    else{
      Pump_ck_Status[3] = 0;
    }

    if(HAL_GPIO_ReadPin(PUMP5_CHECK_GPIO_Port, PUMP5_CHECK_Pin) == GPIO_PIN_RESET){
      Pump_ck_Status[4] = 1;
    }
    else{
      Pump_ck_Status[4] = 0;
    }
    if(HAL_GPIO_ReadPin(PUMP6_CHECK_GPIO_Port, PUMP6_CHECK_Pin) == GPIO_PIN_RESET){
      Pump_ck_Status[5] = 1;
    }
    else{
      Pump_ck_Status[5] = 0;
    }

}

void Read_Pump_Err(void){

    if(HAL_GPIO_ReadPin(PUMP1_PS_ERR_GPIO_Port, PUMP1_PS_ERR_Pin) == GPIO_PIN_RESET){
      Pump_err_Status[0] = 1;
    }
    else{
      Pump_err_Status[0] = 0;
    }

    if(HAL_GPIO_ReadPin(PUMP2_PS_ERR_GPIO_Port, PUMP2_PS_ERR_Pin) == GPIO_PIN_RESET){
      Pump_err_Status[1] = 1;
    }
    else{
      Pump_err_Status[1] = 0;
    }

    if(HAL_GPIO_ReadPin(PUMP3_PS_ERR_GPIO_Port, PUMP3_PS_ERR_Pin) == GPIO_PIN_RESET){
      Pump_err_Status[2] = 1;
    }
    else{
      Pump_err_Status[2] = 0;
    }

    if(HAL_GPIO_ReadPin(PUMP4_PS_ERR_GPIO_Port, PUMP4_PS_ERR_Pin) == GPIO_PIN_RESET){
      Pump_err_Status[3] = 1;
    }
    else{
      Pump_err_Status[3] = 0;
    }

    if(HAL_GPIO_ReadPin(PUMP5_PS_ERR_GPIO_Port, PUMP5_PS_ERR_Pin) == GPIO_PIN_RESET){
      Pump_err_Status[4] = 1;
    }
    else{
      Pump_err_Status[4] = 0;
    }
    if(HAL_GPIO_ReadPin(PUMP6_PS_ERR_GPIO_Port, PUMP6_PS_ERR_Pin) == GPIO_PIN_RESET){
      Pump_err_Status[5] = 1;
    }
    else{
      Pump_err_Status[5] = 0;
    }

}


void Set_Relay_Avr(void){
  int ck_val;
  if(RY_Status[0] == 1){
    ck_val = 0;
  }
  for(int i=0 ; i< (RY_Status_Avr_Num - 1); i++){
    for(int j=0; j<8 ;j++){
      RY_Status_Avr[j][i] = RY_Status_Avr[j][i+1];
    }
  }
  for(int j=0; j<8 ;j++){
    RY_Status_Avr[j][RY_Status_Avr_Num - 1 ] = RY_Status[j];
  }


  for(int j=0; j<8 ;j++){
    ck_val = 0;
    for(int i=0 ; i< RY_Status_Avr_Num; i++){
      if(RY_Status_Avr[j][i] == 1){
        ck_val = 0;
      }
      else{
        ck_val = 1;
        break;
      }
    }

    if(ck_val == 0){
      RY_Status_Avr_Val[j] = 1;
    }
    else{
      RY_Status_Avr_Val[j] = 0;
    }

  }

  if(RY_Status_Avr_Val[0] == 1){
    PUMP1_ON();
  }
  else{
    PUMP1_OFF();
  }

  if(RY_Status_Avr_Val[1] == 1){
    PUMP2_ON();
  }
  else{
    PUMP2_OFF();
  }

  if(RY_Status_Avr_Val[2] == 1){
    PUMP3_ON();
  }
  else{
    PUMP3_OFF();
  }

  if(RY_Status_Avr_Val[3] == 1){
    PUMP4_ON();
  }
  else{
    PUMP4_OFF();
  }

  if(RY_Status_Avr_Val[4] == 1){
    PUMP5_ON();
  }
  else{
    PUMP5_OFF();
  }

  if(RY_Status_Avr_Val[5] == 1){
    PUMP6_ON();
  }
  else{
    PUMP6_OFF();
  }

  if(RY_Status_Avr_Val[6] == 1){
    PUMP7_ON();
  }
  else{
    PUMP7_OFF();
  }

}
void Set_Relay(void){

  if(RY_Status[0] == 1){
      PUMP1_ON();
    }
    else{
      PUMP1_OFF();
    }

    if(RY_Status[0] == 1){
      PUMP1_ON();
    }
    else{
      PUMP1_OFF();
    }

    if(RY_Status[1] == 1){
      PUMP2_ON();
    }
    else{
      PUMP2_OFF();
    }

    if(RY_Status[2] == 1){
      PUMP3_ON();
    }
    else{
      PUMP3_OFF();
    }

    if(RY_Status[3] == 1){
      PUMP4_ON();
    }
    else{
      PUMP4_OFF();
    }

    if(RY_Status[4] == 1){
      PUMP5_ON();
    }
    else{
      PUMP5_OFF();
    }

    if(RY_Status[5] == 1){
      PUMP6_ON();
    }
    else{
      PUMP6_OFF();
    }

    if(RY_Status[6] == 1){
      PUMP7_ON();
    }
    else{
      PUMP7_OFF();
    }

}

void Well_GPIO_Set(void){

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /*Configure GPIO pins : ADDR_DIP0_Pin */
  GPIO_InitStruct.Pin = ADDR_DIP0_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

}

#define Sub_MCC_R_length      15

void SUB_Com_SW_V(void){

	uint8_t Uart_crc;

    Uart_tx_buf[0] = 0x53;    //S
    Uart_tx_buf[1] = 0x54;    //T
    Uart_tx_buf[2] = 0x53;    //S
    Uart_tx_buf[3] = 0x76;    //v
    Uart_tx_buf[4] = 0x52;    //MCC R
    Uart_tx_buf[5] = MCC_R_Address[0];    //address
    Uart_tx_buf[6] = F_Version_Year;
    Uart_tx_buf[7] = F_Version_Month;
    Uart_tx_buf[8] = F_Version_Day;
    Uart_tx_buf[9] = F_Version_Hour;
    Uart_tx_buf[10] = F_Version_Min;
    Uart_tx_buf[11] = F_Version_Sec;
    Uart_tx_buf[12] = 0x00;   //CRC
    Uart_tx_buf[13] = 0x45;   //E
    Uart_tx_buf[14] = 0x44;   //D


    for(int i = 0; i <Sub_MCC_R_length - 5 ; i++){
      Uart_crc = Uart_crc ^ Uart_tx_buf[i+2];
    }
    Uart_tx_buf[Sub_MCC_R_length-3] = Uart_crc;


    HAL_GPIO_WritePin(RS485_DE_GPIO_Port , RS485_DE_Pin , GPIO_PIN_SET);
    HAL_GPIO_WritePin(RS485_RE_GPIO_Port , RS485_RE_Pin , GPIO_PIN_SET);

    HAL_Delay(1);
    if(HAL_UART_Transmit(&huart2, Uart_tx_buf, Sub_MCC_R_length, 1000)!= HAL_OK)
        {
          Error_Handler();
        }

    HAL_Delay(1);

    HAL_GPIO_WritePin(RS485_DE_GPIO_Port , RS485_DE_Pin , GPIO_PIN_RESET);
    HAL_GPIO_WritePin(RS485_RE_GPIO_Port , RS485_RE_Pin , GPIO_PIN_RESET);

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
