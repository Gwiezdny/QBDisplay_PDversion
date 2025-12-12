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
#include "stm32g0xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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
#define COLUMN7_Pin GPIO_PIN_11
#define COLUMN7_GPIO_Port GPIOC
#define COLUMN5_Pin GPIO_PIN_12
#define COLUMN5_GPIO_Port GPIOC
#define LEVEL7_Pin GPIO_PIN_0
#define LEVEL7_GPIO_Port GPIOC
#define ROW3_Pin GPIO_PIN_1
#define ROW3_GPIO_Port GPIOC
#define ROW7_Pin GPIO_PIN_2
#define ROW7_GPIO_Port GPIOC
#define OE_Pin GPIO_PIN_3
#define OE_GPIO_Port GPIOC
#define espTX_Pin GPIO_PIN_4
#define espTX_GPIO_Port GPIOC
#define espTXC5_Pin GPIO_PIN_5
#define espTXC5_GPIO_Port GPIOC
#define LEVEL6_Pin GPIO_PIN_2
#define LEVEL6_GPIO_Port GPIOB
#define LEVEL3_Pin GPIO_PIN_10
#define LEVEL3_GPIO_Port GPIOB
#define LEVEL2_Pin GPIO_PIN_13
#define LEVEL2_GPIO_Port GPIOB
#define LEVEL4_Pin GPIO_PIN_15
#define LEVEL4_GPIO_Port GPIOB
#define ROW1_Pin GPIO_PIN_6
#define ROW1_GPIO_Port GPIOC
#define LEVEL1_Pin GPIO_PIN_8
#define LEVEL1_GPIO_Port GPIOD
#define LEVEL0_Pin GPIO_PIN_9
#define LEVEL0_GPIO_Port GPIOD
#define COLUMN1_Pin GPIO_PIN_15
#define COLUMN1_GPIO_Port GPIOA
#define ROW0_Pin GPIO_PIN_8
#define ROW0_GPIO_Port GPIOC
#define espRST_Pin GPIO_PIN_9
#define espRST_GPIO_Port GPIOC
#define COLUMN4_Pin GPIO_PIN_0
#define COLUMN4_GPIO_Port GPIOD
#define ROW5_Pin GPIO_PIN_1
#define ROW5_GPIO_Port GPIOD
#define ROW4_Pin GPIO_PIN_2
#define ROW4_GPIO_Port GPIOD
#define COLUMN3_Pin GPIO_PIN_3
#define COLUMN3_GPIO_Port GPIOD
#define COLUMN2_Pin GPIO_PIN_4
#define COLUMN2_GPIO_Port GPIOD
#define ROW6_Pin GPIO_PIN_5
#define ROW6_GPIO_Port GPIOD
#define ROW2_Pin GPIO_PIN_6
#define ROW2_GPIO_Port GPIOD
#define LEVEL5_Pin GPIO_PIN_6
#define LEVEL5_GPIO_Port GPIOB
#define COLUMN0_Pin GPIO_PIN_7
#define COLUMN0_GPIO_Port GPIOB
#define espEN_Pin GPIO_PIN_8
#define espEN_GPIO_Port GPIOB
#define COLUMN6_Pin GPIO_PIN_10
#define COLUMN6_GPIO_Port GPIOC

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
