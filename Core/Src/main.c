// ELEC1620 Unit 4 - Assessment Template
// Washing Machine Control Panel
//
// IMPORTANT:
// - This project has been configured for you in the .ioc file.
// - Do not change the pin assignments.
// - Complete the assessment by editing this main.c file only.
// - Place your code inside the USER CODE BEGIN/END markers so it
//   survives any future CubeMX regeneration.
//
// -----------------------------------------------------------------------------
// PRE-CONFIGURED PIN CONNECTIONS (verified against .ioc)
// -----------------------------------------------------------------------------
//
// LEDs (digital outputs)
// PC_0  -> LED1
// PC_1  -> LED2
// PB_0  -> LED3
// PA_4  -> LED4
//
// Buttons (digital inputs)
// PC_10 -> Button1
// PC_11 -> Button2
// PD_2  -> Button3
// PC_13 -> Blue user button on Nucleo (EXTI falling-edge, optional)
//
// Potentiometers (use read_adc_channel with these macros)
// PA_5  -> Pot1  -> ADC_CHANNEL_10
// PA_6  -> Pot2  -> ADC_CHANNEL_11
// PA_7  -> Pot3  -> ADC_CHANNEL_12
//
// Sensors
// PC_2  -> LDR   -> ADC_CHANNEL_3
// PC_3  -> TMP   -> ADC_CHANNEL_4
// PA_1  -> FSR   -> ADC_CHANNEL_6
//
// RGB LED (PWM, 1 kHz)
// PB_3  -> TIM2_CH2
// PB_4  -> TIM3_CH1
// PB_5  -> TIM3_CH2
//
// Buzzer (PWM, 1 kHz)
// PA_15 -> TIM2_CH1
//
// 7-Segment Display (digital outputs)
// PB_1, PB_2, PB_11, PB_12, PA_11, PA_12, PB_14, PB_15
//
// Serial (USART2 over ST-Link VCP, 115200 8N1)
// PA_2  -> USART2 TX
// PA_3  -> USART2 RX
//
// Useful HAL calls:
//   HAL_GPIO_ReadPin(GPIOx, GPIO_PIN_n)         -> read button
//   HAL_GPIO_WritePin(GPIOx, GPIO_PIN_n, state) -> set LED / 7-seg segment
//   HAL_GPIO_TogglePin(GPIOx, GPIO_PIN_n)
//   read_adc_channel(ADC_CHANNEL_n)             -> 0..4095 (12-bit)
//   HAL_TIM_PWM_Start(&htimX, TIM_CHANNEL_Y)    -> enable a PWM channel
//   __HAL_TIM_SET_COMPARE(&htimX, TIM_CHANNEL_Y, duty)  -> 0..999 duty
//   HAL_UART_Transmit(&huart2, buf, len, HAL_MAX_DELAY)
//   HAL_Delay(ms)

#include "main.h"
#include "adc.h"
#include "stm32l4xx_hal_adc.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/_intsup.h>

/* USER CODE BEGIN PFP */
uint32_t read_adc_channel(uint32_t channel);
void Set_RGB_Color(uint32_t r, uint32_t g, uint32_t b);
void buzzer_play_tone(uint32_t frequency_hz, uint32_t duration_ms);
void buzzer_silence(uint32_t duration_ms);
void play_startup_melody(void);

#define NOTE_C4   262
#define NOTE_D4   294
#define NOTE_E4   330
#define NOTE_F4   349
#define NOTE_G4   392
#define NOTE_A4   440
#define NOTE_B4   494
#define NOTE_C5   523


int display_num = 0;

// System States
typedef enum { SYS_OFF, SYS_ON, SYS_RUNNING } SystemState;
SystemState current_state = SYS_OFF;
uint32_t run_time = 0;

// Button state variables for edge detection
uint8_t bottom1_state = 0;
uint8_t bottom2_state = 0;
uint8_t bottom3_state = 0;

//Potentiometers value
uint16_t pol_value1 = 0;
uint16_t pol_value2 = 0;
uint16_t pol_value3 = 0;
//sensor value 
uint32_t LDR_value = 0;
uint32_t TMP_value = 0;
uint32_t FSR_value = 0;


/* USER CODE END PFP */

void SystemClock_Config(void);

int main(void)
{


  HAL_Init();
  SystemClock_Config();

  MX_GPIO_Init();
  MX_USART2_UART_Init();
  MX_ADC1_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();

  /* Start all PWM channels so duty cycle changes take effect immediately. */
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);   /* Buzzer    */
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);   /* RGB - PB3 */
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);   /* RGB - PB4 */
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);   /* RGB - PB5 */

  char msg[200];
  sprintf(msg, "ELEC1620 Unit 4 Assessment\r\n");
  HAL_UART_Transmit(&huart2, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);

  /* ================= STUDENT EDIT START =================

     Minimum required functions:
     1) Power function
     2) Wash cycle selection function
     3) Parameter check function
     4) Run function
     5) Status interface function (serial output)

     Notes:
     - The pin assignments are already configured for you.
     - You should create your own variable definitions and program logic.
     - You may add helper variables and helper functions if needed.

     Example interpretation:
     - Button1 = Power ON/OFF
     - Button2 = Change wash cycle
     - Button3 = Start / Run
     - Sensors = parameter checks
     - LEDs / serial output = status indication */

  /* USER CODE BEGIN WHILE */
  while (1)
  {

    uint8_t bottom1_state = 0;
    uint8_t bottom2_state = 0;
    uint8_t bottom3_state = 0;
    /* Write your main control code here.

       You may wish to:
       - read button states
       - read one or more sensor values
       - control LEDs or other outputs
       - send useful messages to the serial terminal */


    //detected bottom state 
    bottom1_state = Check_Button_State(GPIOC, GPIO_PIN_10);
    bottom2_state = Check_Button_State(GPIOC, GPIO_PIN_11);
    bottom3_state = Check_Button_State(GPIOD, GPIO_PIN_2);

    //change the wash cycle
    // if(bottom1_state == 1 || bottom2_state == 1 || bottom3_state == 1)
    // {
    //   display_num ++;
    //   if(display_num == 16)
    //   {
    //     display_num = 0;
    //     all_segments_off();
    //   }

    //   bottom1_state = 0;
    //   bottom2_state = 0;
    //   bottom3_state = 0;
    // }

    
    //display the wash cycle
    //display_hex_digit(display_num);

    // Potentiometers (use read_adc_channel with these macros)
    // PA_5  -> Pot1  -> ADC_CHANNEL_10
    // PA_6  -> Pot2  -> ADC_CHANNEL_11
    // PA_7  -> Pot3  -> ADC_CHANNEL_12
    pol_value1 = read_adc_channel(ADC_CHANNEL_10);
    pol_value2 = read_adc_channel(ADC_CHANNEL_11);
    pol_value3 = read_adc_channel(ADC_CHANNEL_12);

    // Sensors
    // PC_2  -> LDR   -> ADC_CHANNEL_3
    // PC_3  -> TMP   -> ADC_CHANNEL_4
    // PA_1  -> FSR   -> ADC_CHANNEL_6
    LDR_value = read_adc_channel(ADC_CHANNEL_3);
    TMP_value = read_adc_channel(ADC_CHANNEL_4);
    FSR_value = read_adc_channel(ADC_CHANNEL_6);

    float FSR_Percent = ((float)FSR_value / 4095.0f) * 100.0f;
    float LDR_Percent = ((float)LDR_value / 4095.0f) * 100.0f;
    float TMP_Celsius = (((float)TMP_value / 4095.0f) * 3.3f) / 0.01f;

    //Power on
    if (bottom1_state == 1) {
      if (current_state == SYS_OFF) {
        current_state = SYS_ON;
        display_num = 1;
        Set_RGB_Color(0, 50, 0); // Green indicating IDLE
        buzzer_play_tone(NOTE_C5, 200); buzzer_silence(50);
      } else {
        current_state = SYS_OFF;
        all_segments_off();
        Set_RGB_Color(0, 0, 0);
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, GPIO_PIN_RESET);
        play_startup_melody();
      }
    }

    //power off
    if (current_state == SYS_OFF) {
      memset(msg, 0, sizeof(msg));
      sprintf(msg, "Status: SYSTEM OFF\r\n");
      HAL_UART_Transmit(&huart2, (uint8_t *)msg, strlen(msg), 10);
      HAL_Delay(200);
      continue;
    }

    //Wash cycle selection and hold the 
    if (current_state == SYS_ON && bottom2_state == 1) {
      display_num++;
      if (display_num > 15) display_num = 1;
      buzzer_play_tone(NOTE_E4, 100); buzzer_silence(50);
    }
    else if (current_state == SYS_ON && bottom2_state == 2) {
      display_num = 1;
      buzzer_play_tone(NOTE_E4, 100); buzzer_silence(50);
    }
    
    if (current_state == SYS_ON) {
      display_hex_digit(display_num);
      Set_RGB_Color(0, 50, 0); // Green IDLE
    }

    // Parameter Check
    // Suppose FSR > 20% means door closed. TMP < 50C is safe temp.
    uint8_t parameters_safe = (FSR_Percent > 20.0f && TMP_Celsius < 50.0f);

    if (current_state == SYS_ON && bottom3_state == 1) {
      if (parameters_safe) {
        current_state = SYS_RUNNING;
        run_time = display_num * 20; // Simulated run time
        Set_RGB_Color(0, 0, 50); // Blue RUNNING
        buzzer_play_tone(NOTE_G4, 300); buzzer_silence(50);
      } else {
        // Error state, buzz warning
        Set_RGB_Color(50, 0, 0); // Red ERROR
        buzzer_play_tone(NOTE_A4, 150); buzzer_silence(50);
        buzzer_play_tone(NOTE_A4, 150); buzzer_silence(50);
      }
    }

    if (current_state == SYS_RUNNING) {
      HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_0); // Toggle LED1 while running
      
      if (run_time > 0) {
        run_time--;
        display_hex_digit(run_time/20);
      } else {
        current_state = SYS_ON; // Finished
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, GPIO_PIN_RESET);
        Set_RGB_Color(0, 50, 0); 
        play_startup_melody(); // Finish tune
      }
    }

    // serial output
    memset(msg, 0, sizeof(msg));
    sprintf(msg, "State: %s\tCycle: %d\tFSR(Door): %d%%\tTMP: %d C\t LDR: %d\tTime Left: %lu\r\n", 
           (current_state == SYS_RUNNING) ? "RUNNING" : "IDLE   ", 
           display_num, (int)FSR_Percent, (int)TMP_Celsius, (int)LDR_Percent, run_time);

    HAL_UART_Transmit(&huart2, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);

    HAL_Delay(50);
    buzzer_silence(10);
  }
  /* USER CODE END WHILE */
}

/* ================= STUDENT EDIT END ================= */


/* ----- Boilerplate below this line: do not edit ----- */

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 10;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                              | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}

uint32_t read_adc_channel(uint32_t channel)
{
  ADC_ChannelConfTypeDef sConfig = {0};
  uint32_t value = 0;

  sConfig.Channel = channel;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_47CYCLES_5;
  sConfig.SingleDiff = ADC_SINGLE_ENDED;
  sConfig.OffsetNumber = ADC_OFFSET_NONE;
  sConfig.Offset = 0;

  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  HAL_ADC_Start(&hadc1);

  if (HAL_ADC_PollForConversion(&hadc1, 100) == HAL_OK)
  {
    value = HAL_ADC_GetValue(&hadc1);
  }

  HAL_ADC_Stop(&hadc1);

  return value;
}

void Set_RGB_Color(uint32_t g, uint32_t r, uint32_t b) {
    if(r > 999) r = 999;
    if(g > 999) g = 999;
    if(b > 999) b = 999;
    
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, r); // Red
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, g); // Green
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, b); // Blue
}

//buzzer function 

void buzzer_play_tone(uint32_t frequency_hz, uint32_t duration_ms)
{
  uint32_t prescaler = 79;
  uint32_t period;

  if (frequency_hz == 0)
  {
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);
    HAL_Delay(duration_ms);
    return;
  }

  /*
   With prescaler = 79, the timer tick is approximately 1 MHz
   when the timer clock is 80 MHz.
  */
  period = (1000000U / frequency_hz) - 1U;

  __HAL_TIM_SET_PRESCALER(&htim2, prescaler);
  __HAL_TIM_SET_AUTORELOAD(&htim2, period);
  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, (period + 1U) / 2U);

  HAL_Delay(duration_ms);

  /* Brief gap between notes */
  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);
  HAL_Delay(30);
}

void buzzer_silence(uint32_t duration_ms)
{
  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);
  HAL_Delay(duration_ms);
}

void play_startup_melody(void)
{
  /*
   Example startup melody:
   C4, D4, E4, G4
  */
  buzzer_play_tone(NOTE_C4, 250);
  buzzer_play_tone(NOTE_D4, 250);
  buzzer_play_tone(NOTE_E4, 250);
  buzzer_play_tone(NOTE_G4, 400);
  buzzer_silence(250);
}
