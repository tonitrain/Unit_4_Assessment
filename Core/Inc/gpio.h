/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.h
  * @brief   This file contains all the function prototypes for
  *          the gpio.c file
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
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GPIO_H__
#define __GPIO_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */
#define BUTTON_ACTIVE_LEVEL GPIO_PIN_SET
#define DEBOUNCE_TIME 20             
#define LONG_PRESS_TIME 1000         



/*
Bit order used in this template:

bit0 -> Segment 1
bit1 -> Segment 2
bit2 -> Segment 3
bit3 -> Segment 4
bit4 -> Segment 5
bit5 -> Segment 6
bit6 -> Segment 7
bit7 -> Decimal Point

Use the one-by-one segment test at the start of the program,
together with the 7-segment diagram provided in the lab sheet,
to determine which physical segment matches each bit position.
*/

#define SEG1_GPIO_Port GPIOB
#define SEG1_Pin       GPIO_PIN_2

#define SEG2_GPIO_Port GPIOB
#define SEG2_Pin       GPIO_PIN_1

#define SEG3_GPIO_Port GPIOB
#define SEG3_Pin       GPIO_PIN_15

#define SEG4_GPIO_Port GPIOB
#define SEG4_Pin       GPIO_PIN_14

#define SEG5_GPIO_Port GPIOA
#define SEG5_Pin       GPIO_PIN_12

#define SEG6_GPIO_Port GPIOA
#define SEG6_Pin       GPIO_PIN_11

#define SEG7_GPIO_Port GPIOB
#define SEG7_Pin       GPIO_PIN_12

#define SEG8_GPIO_Port GPIOB
#define SEG8_Pin       GPIO_PIN_11

/*
Each entry in this array contains the segment pattern for one hexadecimal digit.

The first two values (0 and 1) have been provided for you.
Use your segment mapping to complete the remaining values for 2 to F.
*/

/* STUDENT EDIT START: complete the hex digit table */
extern uint8_t HexDigits[16];

/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

void MX_GPIO_Init(void);

/* USER CODE BEGIN Prototypes */
uint8_t Check_Button_State(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);



void display_hex_digit(uint8_t digit);
void write_segments_raw(uint8_t value);
void all_segments_off(void);

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*__ GPIO_H__ */

