/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32l4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

void SUB_Com_SW_V(void);

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define RS485_DE_Pin GPIO_PIN_13
#define RS485_DE_GPIO_Port GPIOC
#define RS485_RE_Pin GPIO_PIN_14
#define RS485_RE_GPIO_Port GPIOC
#define PUMP1_CHECK_Pin GPIO_PIN_15
#define PUMP1_CHECK_GPIO_Port GPIOC
#define PUMP2_CHECK_Pin GPIO_PIN_0
#define PUMP2_CHECK_GPIO_Port GPIOH
#define PUMP3_CHECK_Pin GPIO_PIN_1
#define PUMP3_CHECK_GPIO_Port GPIOH
#define PUMP4_CHECK_Pin GPIO_PIN_0
#define PUMP4_CHECK_GPIO_Port GPIOA
#define PUMP5_CHECK_Pin GPIO_PIN_1
#define PUMP5_CHECK_GPIO_Port GPIOA
#define PUMP6_CHECK_Pin GPIO_PIN_4
#define PUMP6_CHECK_GPIO_Port GPIOA
#define ADDR_DIP2_Pin GPIO_PIN_5
#define ADDR_DIP2_GPIO_Port GPIOA
#define PUMP1_AUTO_Pin GPIO_PIN_6
#define PUMP1_AUTO_GPIO_Port GPIOA
#define PUMP2_AUTO_Pin GPIO_PIN_7
#define PUMP2_AUTO_GPIO_Port GPIOA
#define PUMP3_AUTO_Pin GPIO_PIN_0
#define PUMP3_AUTO_GPIO_Port GPIOB
#define PUMP4_AUTO_Pin GPIO_PIN_1
#define PUMP4_AUTO_GPIO_Port GPIOB
#define PUMP5_AUTO_Pin GPIO_PIN_2
#define PUMP5_AUTO_GPIO_Port GPIOB
#define PUMP6_AUTO_Pin GPIO_PIN_10
#define PUMP6_AUTO_GPIO_Port GPIOB
#define PUMP7_AUTO_Pin GPIO_PIN_11
#define PUMP7_AUTO_GPIO_Port GPIOB
#define RUN_LED_Pin GPIO_PIN_12
#define RUN_LED_GPIO_Port GPIOB
#define PUMP1_PS_ERR_Pin GPIO_PIN_13
#define PUMP1_PS_ERR_GPIO_Port GPIOB
#define PUMP2_PS_ERR_Pin GPIO_PIN_14
#define PUMP2_PS_ERR_GPIO_Port GPIOB
#define PUMP3_PS_ERR_Pin GPIO_PIN_15
#define PUMP3_PS_ERR_GPIO_Port GPIOB
#define PUMP4_PS_ERR_Pin GPIO_PIN_8
#define PUMP4_PS_ERR_GPIO_Port GPIOA
#define PUMP5_PS_ERR_Pin GPIO_PIN_9
#define PUMP5_PS_ERR_GPIO_Port GPIOA
#define PUMP6_PS_ERR_Pin GPIO_PIN_10
#define PUMP6_PS_ERR_GPIO_Port GPIOA
#define ADDR_DIP0_Pin GPIO_PIN_15
#define ADDR_DIP0_GPIO_Port GPIOA
#define ADDR_DIP1_Pin GPIO_PIN_3
#define ADDR_DIP1_GPIO_Port GPIOB
#define PUMP1_PS_Pin GPIO_PIN_4
#define PUMP1_PS_GPIO_Port GPIOB
#define PUMP2_PS_Pin GPIO_PIN_5
#define PUMP2_PS_GPIO_Port GPIOB
#define PUMP3_PS_Pin GPIO_PIN_6
#define PUMP3_PS_GPIO_Port GPIOB
#define PUMP4_PS_Pin GPIO_PIN_7
#define PUMP4_PS_GPIO_Port GPIOB
#define PUMP5_PS_Pin GPIO_PIN_8
#define PUMP5_PS_GPIO_Port GPIOB
#define PUMP6_PS_Pin GPIO_PIN_9
#define PUMP6_PS_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

void PUMP1_ON(void);
void PUMP1_OFF(void);
void PUMP2_ON(void);
void PUMP2_OFF(void);
void PUMP3_ON(void);
void PUMP3_OFF(void);
void PUMP4_ON(void);
void PUMP4_OFF(void);
void PUMP5_ON(void);
void PUMP5_OFF(void);
void PUMP6_ON(void);
void PUMP6_OFF(void);
void PUMP7_ON(void);
void PUMP7_OFF(void);

void SW_Com(void);
void Read_Pump_Ps(void);
void Read_Pump_Ck(void);
void Read_Pump_Err(void);
void Set_Relay(void);
void Well_GPIO_Set(void);

void Set_Relay_Avr(void);

#define rx2_buf_len 40
extern uint8_t Uart_rx2_buf[rx2_buf_len] ;
extern uint8_t Uart_rx2_buf_tmp[3] ;
extern int rx2_State ;
extern int rx2_buf_count;
extern int rx2_buf_count_tmp;
extern int rx2_Receive_complete;

#define tx_buf_len 15
extern uint8_t Uart_tx_buf[tx_buf_len] ;

extern uint8_t RY_Status[8] ;
extern uint8_t Pump_ps_Status[8] ;
extern uint8_t Pump_ck_Status[8] ;
extern uint8_t Pump_err_Status[8] ;

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
