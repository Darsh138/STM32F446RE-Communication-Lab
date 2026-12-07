
/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : UART Based Production Line Monitoring System
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <stdio.h>
#include <string.h>

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */

uint8_t rx_byte;

uint8_t running = 0;

uint16_t count = 0;

int16_t temp_x10 = 365;

char msg[96];

uint32_t last_report_tick = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);

/* USER CODE BEGIN PFP */

static void uart_print(const char *s);
static void Start_Machine(void);
static void Stop_Machine(void);
static void Reset_Machine(void);
static void Display_Status(void);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* Send a string through UART */
static void uart_print(const char *s)
{
    HAL_UART_Transmit(&huart1,
                      (uint8_t *)s,
                      strlen(s),
                      100);
}

/* Start machine */
static void Start_Machine(void)
{
    running = 1;

    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);

    uart_print("\r\nMachine Started!\r\n");
    uart_print("Status: RUNNING\r\n");

    last_report_tick = HAL_GetTick();
}

/* Stop machine */
static void Stop_Machine(void)
{
    running = 0;

    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);

    uart_print("\r\nMachine Stopped!\r\n");
    uart_print("Status: STOPPED\r\n");
}

/* Reset machine */
static void Reset_Machine(void)
{
    running = 0;
    count = 0;
    temp_x10 = 365;

    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);

    uart_print("\r\nMachine Reset!\r\n");
    uart_print("Production Count: 0\r\n");
    uart_print("Temperature: 36.5 C\r\n");
    uart_print("Status: STOPPED\r\n");
}

/* Display machine information */
static void Display_Status(void)
{
    snprintf(msg, sizeof(msg),
             "\r\nMachine: RUNNING\r\n"
             "Temperature: %d.%d C\r\n"
             "Production Count: %u\r\n",
             temp_x10 / 10,
             temp_x10 % 10,
             (unsigned int)count);

    uart_print(msg);
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
    /* Initialize HAL */
    HAL_Init();

    /* Configure system clock */
    SystemClock_Config();

    /* Initialize peripherals */
    MX_GPIO_Init();
    MX_USART1_UART_Init();

    /* USER CODE BEGIN 2 */

    uart_print("\r\n");
    uart_print("================================\r\n");
    uart_print(" STM32 UART MONITORING SYSTEM\r\n");
    uart_print("================================\r\n");
    uart_print("STM32 UART Ready\r\n");
    uart_print("S = START\r\n");
    uart_print("T = STOP\r\n");
    uart_print("R = RESET\r\n");
    uart_print("================================\r\n");

    /* USER CODE END 2 */

    /* Infinite loop */
    /* USER CODE BEGIN WHILE */

    while (1)
    {
        /* Receive command from Virtual Terminal */

        if (HAL_UART_Receive(&huart1,
                             &rx_byte,
                             1,
                             10) == HAL_OK)
        {
            switch (rx_byte)
            {
                case 'S':
                case 's':
                    Start_Machine();
                    break;

                case 'T':
                case 't':
                    Stop_Machine();
                    break;

                case 'R':
                case 'r':
                    Reset_Machine();
                    break;

                case '\r':
                case '\n':
                    /* Ignore Enter key characters */
                    break;

                default:
                    uart_print("\r\nInvalid Command!\r\n");
                    uart_print("Use S, T or R\r\n");
                    break;
            }
        }

        /* Update production data every second */

        if (running &&
            (HAL_GetTick() - last_report_tick >= 1000))
        {
            last_report_tick = HAL_GetTick();

            count++;

            /* Simulated temperature variation */

            temp_x10 = (count % 2) ? 366 : 365;

            Display_Status();
        }
    }

    /* USER CODE END WHILE */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    __HAL_RCC_PWR_CLK_ENABLE();

    __HAL_PWR_VOLTAGESCALING_CONFIG(
        PWR_REGULATOR_VOLTAGE_SCALE2
    );

    RCC_OscInitStruct.OscillatorType =
        RCC_OSCILLATORTYPE_HSI;

    RCC_OscInitStruct.HSIState = RCC_HSI_ON;

    RCC_OscInitStruct.HSICalibrationValue =
        RCC_HSICALIBRATION_DEFAULT;

    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;

    RCC_OscInitStruct.PLL.PLLSource =
        RCC_PLLSOURCE_HSI;

    RCC_OscInitStruct.PLL.PLLM = 16;
    RCC_OscInitStruct.PLL.PLLN = 336;
    RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
    RCC_OscInitStruct.PLL.PLLQ = 7;

    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    RCC_ClkInitStruct.ClockType =
        RCC_CLOCKTYPE_HCLK |
        RCC_CLOCKTYPE_SYSCLK |
        RCC_CLOCKTYPE_PCLK1 |
        RCC_CLOCKTYPE_PCLK2;

    RCC_ClkInitStruct.SYSCLKSource =
        RCC_SYSCLKSOURCE_PLLCLK;

    RCC_ClkInitStruct.AHBCLKDivider =
        RCC_SYSCLK_DIV1;

    RCC_ClkInitStruct.APB1CLKDivider =
        RCC_HCLK_DIV2;

    RCC_ClkInitStruct.APB2CLKDivider =
        RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(
            &RCC_ClkInitStruct,
            FLASH_LATENCY_2) != HAL_OK)
    {
        Error_Handler();
    }
}

/**
  * @brief USART1 Initialization Function
  */
static void MX_USART1_UART_Init(void)
{
    huart1.Instance = USART1;

    huart1.Init.BaudRate = 115200;

    huart1.Init.WordLength = UART_WORDLENGTH_8B;

    huart1.Init.StopBits = UART_STOPBITS_1;

    huart1.Init.Parity = UART_PARITY_NONE;

    huart1.Init.Mode = UART_MODE_TX_RX;

    huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;

    huart1.Init.OverSampling = UART_OVERSAMPLING_16;

    if (HAL_UART_Init(&huart1) != HAL_OK)
    {
        Error_Handler();
    }
}

/**
  * @brief GPIO Initialization Function
  */
static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* Enable GPIO clocks */

    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOH_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    /* LED initial state OFF */

    HAL_GPIO_WritePin(GPIOA,
                      GPIO_PIN_5,
                      GPIO_PIN_RESET);

    /* Configure onboard button */

    GPIO_InitStruct.Pin = B1_Pin;

    GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;

    GPIO_InitStruct.Pull = GPIO_NOPULL;

    HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

    /* Configure PA5 as output */

    GPIO_InitStruct.Pin = GPIO_PIN_5;

    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;

    GPIO_InitStruct.Pull = GPIO_NOPULL;

    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

/**
  * @brief Error Handler
  */
void Error_Handler(void)
{
    __disable_irq();

    while (1)
    {
    }
}

#ifdef USE_FULL_ASSERT

void assert_failed(uint8_t *file, uint32_t line)
{
    /* User may add debugging implementation here */
}

#endif
