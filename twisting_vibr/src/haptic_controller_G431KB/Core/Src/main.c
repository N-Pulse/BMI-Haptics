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
#include "adc.h"
#include "dma.h"
#include "tim.h"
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

COM_InitTypeDef BspCOMInit;

/* USER CODE BEGIN PV */
uint16_t adc_buffer[2];

uint8_t notif_pulses_remaining = 0;
uint32_t notif_timer = 0;
uint8_t notif_is_on = 0;

typedef struct {
    uint16_t p_min, p_max;    // finger pressure
    uint16_t f_min, f_neutral, f_max; // wrist flexion/extention
    uint8_t is_calibrating;
    uint8_t calib_phase;
    uint32_t start_tick;
    uint32_t neutral_accumulator;
    uint32_t neutral_count;
} Calibration_t;

// Nucelo ADC takes value between 0V (=0) and 3.3V (=4095)
Calibration_t calib = {
    .p_min = 0,    .p_max = 3000, // 4095
    .f_min = 950,  .f_neutral = 1700, .f_max = 2300,
    .is_calibrating = 0,
	.calib_phase = 0,
};

//// Servo characterization
//uint16_t max_limit_servo = 30; // degree
//float slope_servo = 33/30;
//uint16_t intercept_servo = 50;
//
//// ERM motors characterization
//uint16_t max_limit_erm = 100; // power percentage
//float slope_erm = 49/100;
//uint16_t intercept_erm = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void Start_System_Calibration(void);
void ERM_Pulses(uint8_t nb_pulses);
void Debug_Print_Sensors(void);
void Debug_Set_ERM(uint8_t motor_id, uint8_t power_percent);
void Debug_Set_Servo(uint8_t angle);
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
  MX_DMA_Init();
  MX_TIM2_Init();
  MX_TIM6_Init();
  MX_ADC2_Init();
  MX_TIM1_Init();
  /* USER CODE BEGIN 2 */
  HAL_ADCEx_Calibration_Start(&hadc2, ADC_SINGLE_ENDED);
  HAL_ADC_Start_DMA(&hadc2, (uint32_t*)adc_buffer, 2);
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1); // ERM 1
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2); // ERM 2
  __HAL_TIM_MOE_ENABLE(&htim1);
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1); // servo
  HAL_TIM_Base_Start_IT(&htim6);
  /* USER CODE END 2 */

  /* Initialize leds */
  BSP_LED_Init(LED_GREEN);

  /* Initialize COM1 port (115200, 8 bits (7-bit data + 1 stop bit), no parity */
  BspCOMInit.BaudRate   = 115200;
  BspCOMInit.WordLength = COM_WORDLENGTH_8B;
  BspCOMInit.StopBits   = COM_STOPBITS_1;
  BspCOMInit.Parity     = COM_PARITY_NONE;
  BspCOMInit.HwFlowCtl  = COM_HWCONTROL_NONE;
  if (BSP_COM_Init(COM1, &BspCOMInit) != BSP_ERROR_NONE)
  {
    Error_Handler();
  }

  /* USER CODE BEGIN BSP */

  /* -- Sample board code to send message over COM1 port ---- */
  printf("Welcome to STM32 world !\n\r");

  /* -- Sample board code to switch on leds ---- */
  BSP_LED_On(LED_GREEN);

//  Start_System_Calibration(); // COMMENT THIS LINE TO AVOID HAVING CALIBRATION EACH TIME THE SYSTEM IS TURNED ON
  HAL_Delay(500);

  /* USER CODE END BSP */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  Debug_Print_Sensors();
//	  Test_Motors();

//	  Debug_Set_Servo(0);

//	  Debug_Set_ERM(1, 50);
//	  Debug_Set_ERM(2, 50);
//	  HAL_Delay(1000);
//	  Debug_Set_ERM(1, 0);
//	  Debug_Set_ERM(2, 0);
//	  HAL_Delay(1000);

//	  if (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_13) == GPIO_PIN_SET) { // button to implement in a next iteration
//		  Start_System_Calibration();
//		  HAL_Delay(500); // Anti-rebond simple
//	  }

	  HAL_Delay(100);
      BSP_LED_Toggle(LED_GREEN);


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
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV4;
  RCC_OscInitStruct.PLL.PLLN = 85;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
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

/* USER CODE BEGIN 4 */

void ERM_Pulses(uint8_t nb_pulses) {
	notif_pulses_remaining = nb_pulses;
	notif_timer = 0;
	notif_is_on = 1;
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
  if (htim->Instance == TIM6) {

    // --- 1. Pulse notifier ---
    if (notif_pulses_remaining > 0) {
      notif_timer += 20;
      uint32_t notif_duty = 0;

      if (notif_is_on) {
        notif_duty = 49;
        if (notif_timer >= 200) {
          notif_is_on = 0;
          notif_timer = 0;
        }
      } else {
        notif_duty = 0;
        if (notif_timer >= 200) {
          notif_is_on = 1;
          notif_timer = 0;
          notif_pulses_remaining--;
        }
      }
      __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, notif_duty);
      __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, notif_duty);
      return;
    }

    // --- 2. Calibration ---
    if (calib.is_calibrating) {
      uint32_t elapsed = HAL_GetTick() - calib.start_tick;
      if (elapsed < 5000) { // Phase 1 : Neutral
        calib.calib_phase = 1;
        calib.neutral_accumulator += adc_buffer[1];
        calib.neutral_count++;
      } else if (elapsed < 10000) { // Phase 2 : Extremums
      calib.calib_phase = 2;
      ERM_Pulses(1);
      if (adc_buffer[0] > calib.p_max) calib.p_max = adc_buffer[0];
      if (adc_buffer[1] < calib.f_min) calib.f_min = adc_buffer[1];
      if (adc_buffer[1] > calib.f_max) calib.f_max = adc_buffer[1];
      } else {
        if (calib.neutral_count > 0)
          calib.f_neutral = calib.neutral_accumulator / calib.neutral_count;
        calib.is_calibrating = 0;
        calib.calib_phase = 0;
        BSP_LED_Off(LED_GREEN);
        ERM_Pulses(2);
      }
      return;
    }

    // --- 3. Stimulation ---
    // Pression (PA0) -> Servo (TIM2)
    uint16_t pressure = adc_buffer[0];
    if (pressure > calib.p_max) pressure = calib.p_max;
    uint32_t s_pos = 50 + ((uint32_t)pressure * 50) / 4095;
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, s_pos);

    // Flexion (PA1) -> ERMs (TIM1)
    uint16_t flex = adc_buffer[1];
    int32_t diff;
    static uint32_t pulse_timer = 0;
    uint32_t duty1 = 0, duty2 = 0;
    uint16_t deadzone = 75;

    if (flex > (calib.f_neutral + deadzone)) { // wrist extension
          diff = flex - (calib.f_neutral);
          duty2 = (diff * 30) / (calib.f_max - calib.f_neutral);

          if (duty2 > 49) duty2 = 49;

          duty1 = duty2;
    //      duty1 = 0; // UNCOMMENT THIS LINE IF YOU WANT TO DIFFERENTIATE BETWEEN BOTH VIBRATION MOTORS

          pulse_timer = 0;

        } else if (flex < (calib.f_neutral - deadzone)) { // wrist flexion
          diff = (calib.f_neutral) - flex;
          uint32_t pulse_period = 300 - (diff * 300) / (2*(calib.f_neutral - calib.f_min));
          pulse_timer += 20;

          if (pulse_timer >= pulse_period) pulse_timer = 0;

          if (pulse_timer < (pulse_period/2)) {
        	  duty1 = (diff * 50) / (calib.f_neutral - calib.f_min);
          } else {
            duty1 = 0;
          }

          if (duty1 > 49) duty1=49;

          duty2 = duty1;
    //      duty2 = 0; // UNCOMMENT THIS LINE IF YOU WANT TO DIFFERENTIATE BETWEEN BOTH VIBRATION MOTORS

    } else {
      pulse_timer = 0;
    }

    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, duty1);
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, duty2);
  }
}

void Start_System_Calibration(void) {
    calib.p_max = 0; // Reset pour trouver les nouveaux max
    calib.f_min = 4095;
    calib.f_max = 0;
    calib.neutral_accumulator = 0;
    calib.neutral_count = 0;
    calib.start_tick = HAL_GetTick();
    calib.is_calibrating = 1;
    calib.calib_phase = 1;
    ERM_Pulses(3);
    BSP_LED_On(LED_GREEN);
}

void Debug_Set_ERM(uint8_t motor_id, uint8_t power_percent) {
    if (power_percent > 100) power_percent = 100;

    // Mapping 0-100% vers 0-49 (notre ARR)
    uint32_t pulse = (power_percent * 49) / 100;

    if (motor_id == 1) {
        __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, pulse);
    } else if (motor_id == 2) {
        __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, pulse);
    }
}

void Debug_Set_Servo(uint8_t angle) {
    if (angle > 30) angle = 30;

    // Mapping 0-30° vers 50-83 (Pulse PWM)
    // Formule : Pulse = 50 + (angle * (83-50) / 30)
    uint32_t pulse = 50 + (angle * 33) / 30;

    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, pulse);
}

void Debug_Print_Sensors(void) {
    static uint32_t last_print = 0;

    // On n'affiche que toutes les 100ms pour ne pas saturer l'UART
    if (HAL_GetTick() - last_print > 100) {
        last_print = HAL_GetTick();

        // Calcul de la tension (V) pour vérification hardware
        // On considère que 4095 = 3.3V (Attention au diviseur de tension !)
        float volt_pression = (adc_buffer[0] * 3.3f) / 4095.0f;
        float volt_flexion = (adc_buffer[1] * 3.3f) / 4095.0f;

        printf("\033[2J\033[H"); // Efface l'écran du terminal (ANSI)
        printf("=== DEBUG SYSTEME HAPTIQUE ===\r\n");
        printf("PRESSION (PA0) : %4d | %.2f V\r\n", adc_buffer[0], volt_pression);
        printf("FLEXION  (PA1) : %4d | %.2f V\r\n", adc_buffer[1], volt_flexion);
        printf("------------------------------\r\n");
//        printf("Etat Calibration : %s\r\n", calib.is_calibrating ? "EN COURS..." : "OK");
//        if(calib.is_calibrating) {
//             printf("Temps restant : %lu s\r\n", 20 - (HAL_GetTick() - calib.start_tick)/1000);
//        }
    }
}

void Test_Motors(void) {
//	vibration motors
	uint32_t power_percent = 40;
	uint32_t pulse_ERM = (power_percent * 49) / 100;
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, pulse_ERM);
	__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, pulse_ERM);
//	servo motor
	uint32_t servo_angle = 30;
	uint32_t pulse_servo = 50 + (servo_angle * 33) / 30;
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, pulse_servo);

}

/* USER CODE END 4 */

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

/**
  * @}
  */

/**
  * @}
  */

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
