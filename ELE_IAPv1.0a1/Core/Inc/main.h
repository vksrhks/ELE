/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2020 STMicroelectronics.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f7xx_hal.h"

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
#define USE_IAP_TFTP

#define USER_FLASH_FIRST_PAGE_ADDRESS 0x08020000 /* Only as example see comment */
#define USER_FLASH_LAST_PAGE_ADDRESS  0x080E0000
#define USER_FLASH_END_ADDRESS        0x080FFFFF
/* USER CODE END EM */

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define ENC_BTN_Pin GPIO_PIN_2
#define ENC_BTN_GPIO_Port GPIOE
#define ENC_BTN_EXTI_IRQn EXTI2_IRQn
#define LED_R_Pin GPIO_PIN_4
#define LED_R_GPIO_Port GPIOE
#define LED_G_Pin GPIO_PIN_5
#define LED_G_GPIO_Port GPIOE
#define LED_O_Pin GPIO_PIN_6
#define LED_O_GPIO_Port GPIOE
#define ETH_NRST_Pin GPIO_PIN_11
#define ETH_NRST_GPIO_Port GPIOE
#define OLED_D7_Pin GPIO_PIN_14
#define OLED_D7_GPIO_Port GPIOB
#define OLED_D6_Pin GPIO_PIN_15
#define OLED_D6_GPIO_Port GPIOB
#define OLED_D5_Pin GPIO_PIN_8
#define OLED_D5_GPIO_Port GPIOD
#define OLED_D4_Pin GPIO_PIN_9
#define OLED_D4_GPIO_Port GPIOD
#define OLED_EN_Pin GPIO_PIN_10
#define OLED_EN_GPIO_Port GPIOD
#define OLED_NRW_Pin GPIO_PIN_11
#define OLED_NRW_GPIO_Port GPIOD
#define ENC_A_Pin GPIO_PIN_12
#define ENC_A_GPIO_Port GPIOD
#define ENC_B_Pin GPIO_PIN_13
#define ENC_B_GPIO_Port GPIOD
#define OLED_NDC_Pin GPIO_PIN_14
#define OLED_NDC_GPIO_Port GPIOD
#define OLED_NRES_Pin GPIO_PIN_15
#define OLED_NRES_GPIO_Port GPIOD
#define OLED_NCS_Pin GPIO_PIN_6
#define OLED_NCS_GPIO_Port GPIOC
#define OLED_BS2_Pin GPIO_PIN_7
#define OLED_BS2_GPIO_Port GPIOC
#define OLED_BS1_Pin GPIO_PIN_8
#define OLED_BS1_GPIO_Port GPIOC
#define RLY1A_1_Pin GPIO_PIN_12
#define RLY1A_1_GPIO_Port GPIOC
#define OLED_REGVDD_Pin GPIO_PIN_0
#define OLED_REGVDD_GPIO_Port GPIOD
#define OLED_SHLC_Pin GPIO_PIN_1
#define OLED_SHLC_GPIO_Port GPIOD
#define OLED_SHLS_Pin GPIO_PIN_2
#define OLED_SHLS_GPIO_Port GPIOD
#define OLED_BS0_Pin GPIO_PIN_3
#define OLED_BS0_GPIO_Port GPIOD
#define DE_485_Pin GPIO_PIN_4
#define DE_485_GPIO_Port GPIOD
#define ADS_NDR_Pin GPIO_PIN_3
#define ADS_NDR_GPIO_Port GPIOB
/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
