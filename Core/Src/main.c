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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdbool.h>
#include <string.h>
#include <ESP8266_STM32.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

#define CUBESIZE 8

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart1;
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

	GPIO_TypeDef* LEVEL_Port[8];
	GPIO_TypeDef* COLUMN_Port[8];
	GPIO_TypeDef* ROW_Port[8];
	uint16_t LEVEL_Pin[8];
	uint16_t COLUMN_Pin[8];
	uint16_t ROW_Pin[8];

	//x - column, Y - row, z - level
	bool displayCube[8][8][8];

	char ip_buf[16];
	int8_t animation = 3;
	/*
	 * 0 - blank animation
	 * 1 - all leds on
	 * 2 - edge cube
	 * 3 - pulse cube
	 * 4 - floating planes
	 */
	bool animationChange = true;
	// bool espReceivedData = false;
	volatile uint8_t ch;
	volatile uint8_t espReceiveGapTime = 0;
	volatile bool espReceiveingData = false;
	char rxbuf[2048];
	uint16_t idx = 0;

	struct PulseCubePack{
		int8_t lowerLimit;
		int8_t upperLimit;
		bool collapse;
		int8_t count;
	};

	const char html_page[] =
	"<!doctype html><html lang=\"pl\"><meta charset=\"UTF-8\" />"
	"<title>QBDisplay</title><meta name=\"viewport\" content=\"width=device-width,initial-scale=1\" />"
	"<style>* {margin: 0;padding: 0;box-sizing: border-box;"
	"font-family: sans-serif;}h1 {text-align: center;"
	"margin: 10px 0 20px 0;}body {min-height: 100vh;display: flex;"
	"justify-content: center;align-items: center;padding: 20px;"
	"background: linear-gradient(135deg, #6a11cb, #2575fc);}form {background: rgba(255, 255, 255, 0.95);"
	"padding: 2rem;border-radius: 20px;box-shadow: 0 10px 25px rgba(0, 0, 0, 0.2);"
	"max-width: 450px;width: 100%;}select,input[type=\"submit\"] {width: 100%;padding: 15px;margin: 8px 0;border: none;"
	"border-radius: 10px;font-size: 1rem;}select {background: #f8f9fa;border: 2px solid #e9ecef;}input[type=\"submit\"] {background: #2575fc;color: white;font-weight: bold;cursor: pointer;}</style>"
	"<body><form method=\"get\"><h1>Układ wyświetlania przestrzennych animacji na diodach LED</h1><select id=\"anim\" name=\"anim\">"
	"<option value=\"0\">OFF</option>"
	"<option value=\"1\">Wszystkie diody</option>"
	"<option value=\"2\">Krawędzie kostki</option>"
	"<option value=\"3\">Pulsujący sześcian</option>"
	"<option value=\"4\">Płaszczyzny</option>"
	"</select><input type=\"submit\" value=\"Submit\" />"
	"</form></body></html>";


/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_USART1_UART_Init(void);
/* USER CODE BEGIN PFP */

int _write(int file, char *ptr, int len) {
	HAL_UART_Transmit(&huart2, (uint8_t *)ptr, len, 100);
	return len;
}

void InitPinTab(){
	  LEVEL_Pin[0] = LEVEL0_Pin;
	  LEVEL_Pin[1] = LEVEL1_Pin;
	  LEVEL_Pin[2] = LEVEL2_Pin;
	  LEVEL_Pin[3] = LEVEL3_Pin;
	  LEVEL_Pin[4] = LEVEL4_Pin;
	  LEVEL_Pin[5] = LEVEL5_Pin;
	  LEVEL_Pin[6] = LEVEL6_Pin;
	  LEVEL_Pin[7] = LEVEL7_Pin;
	  COLUMN_Pin[0] = COLUMN0_Pin;
	  COLUMN_Pin[1] = COLUMN1_Pin;
	  COLUMN_Pin[2] = COLUMN2_Pin;
	  COLUMN_Pin[3] = COLUMN3_Pin;
	  COLUMN_Pin[4] = COLUMN4_Pin;
	  COLUMN_Pin[5] = COLUMN5_Pin;
	  COLUMN_Pin[6] = COLUMN6_Pin;
	  COLUMN_Pin[7] = COLUMN7_Pin;
	  ROW_Pin[0] = ROW0_Pin;
	  ROW_Pin[1] = ROW1_Pin;
	  ROW_Pin[2] = ROW2_Pin;
	  ROW_Pin[3] = ROW3_Pin;
	  ROW_Pin[4] = ROW4_Pin;
	  ROW_Pin[5] = ROW5_Pin;
	  ROW_Pin[6] = ROW6_Pin;
	  ROW_Pin[7] = ROW7_Pin;
}

void InitPortTab(){
	LEVEL_Port[0] = LEVEL0_GPIO_Port;
	LEVEL_Port[1] = LEVEL1_GPIO_Port;
	LEVEL_Port[2] = LEVEL2_GPIO_Port;
	LEVEL_Port[3] = LEVEL3_GPIO_Port;
	LEVEL_Port[4] = LEVEL4_GPIO_Port;
	LEVEL_Port[5] = LEVEL5_GPIO_Port;
	LEVEL_Port[6] = LEVEL6_GPIO_Port;
	LEVEL_Port[7] = LEVEL7_GPIO_Port;
	COLUMN_Port[0] = COLUMN0_GPIO_Port;
	COLUMN_Port[1] = COLUMN1_GPIO_Port;
	COLUMN_Port[2] = COLUMN2_GPIO_Port;
	COLUMN_Port[3] = COLUMN3_GPIO_Port;
	COLUMN_Port[4] = COLUMN4_GPIO_Port;
	COLUMN_Port[5] = COLUMN5_GPIO_Port;
	COLUMN_Port[6] = COLUMN6_GPIO_Port;
	COLUMN_Port[7] = COLUMN7_GPIO_Port;
	ROW_Port[0] = ROW0_GPIO_Port;
	ROW_Port[1] = ROW1_GPIO_Port;
	ROW_Port[2] = ROW2_GPIO_Port;
	ROW_Port[3] = ROW3_GPIO_Port;
	ROW_Port[4] = ROW4_GPIO_Port;
	ROW_Port[5] = ROW5_GPIO_Port;
	ROW_Port[6] = ROW6_GPIO_Port;
	ROW_Port[7] = ROW7_GPIO_Port;
}

void DrawCube(){
	for(int8_t level = 0; level < CUBESIZE; level++){
		for(int8_t row = 0; row < CUBESIZE; row++){
			for(int8_t column = 0; column < CUBESIZE; column++){
				if(displayCube[column][row][level] == 1){
					HAL_GPIO_WritePin(COLUMN_Port[column], COLUMN_Pin[column], GPIO_PIN_SET);
				} else {
					HAL_GPIO_WritePin(COLUMN_Port[column], COLUMN_Pin[column], GPIO_PIN_RESET);
				}
			}

			HAL_GPIO_WritePin(ROW_Port[row], ROW_Pin[row], GPIO_PIN_SET);
			//HAL_Delay(10);
			HAL_GPIO_WritePin(ROW_Port[row], ROW_Pin[row], GPIO_PIN_RESET);
		}
		HAL_GPIO_WritePin(LEVEL_Port[level], LEVEL_Pin[level], GPIO_PIN_SET);
		HAL_Delay(0.7);
		HAL_GPIO_WritePin(LEVEL_Port[level], LEVEL_Pin[level], GPIO_PIN_RESET);
	}
}

void FullCube(){
	for(int8_t level = 0; level < CUBESIZE; level++){
		for(int8_t row = 0; row < CUBESIZE; row++){
			for(int8_t column = 0; column < CUBESIZE; column++){
				displayCube[column][row][level] = 1;
			}
		}
	}
}

void ClearCube(){
	for(int8_t level = 0; level < CUBESIZE; level++){
		for(int8_t row = 0; row < CUBESIZE; row++){
			for(int8_t column = 0; column < CUBESIZE; column++){
				displayCube[column][row][level] = 0;
			}
		}
	}
}

void EdgeCube(){
	int8_t tmp = 0;
	for(int8_t level = 0; level < CUBESIZE; level++){
		for(int8_t row = 0; row < CUBESIZE; row++){
			for(int8_t column = 0; column < CUBESIZE; column++){
				if(column == 0 || column == (CUBESIZE - 1)){ tmp++; }
				if(row == 0 || row == (CUBESIZE - 1)){ tmp++; }
				if(level == 0 || level == (CUBESIZE - 1)){ tmp++; }
				if(tmp >= 2){
					displayCube[column][row][level] = 1;
				} else {
					displayCube[column][row][level] = 0;
				}
				tmp = 0;
			}

		}
	}
}


void PulseCube(int8_t tmpLowerLimit, int8_t tmpUpperLimit){
	int8_t tmp = 0;

	for(int8_t level = 0; level < CUBESIZE; level++){
			for(int8_t row = 0; row < CUBESIZE; row++){
				for(int8_t column = 0; column < CUBESIZE; column++){
					if(column == tmpLowerLimit || column == tmpUpperLimit){ tmp++; }
					if(row == tmpLowerLimit || row == tmpUpperLimit){ tmp++; }
					if(level == tmpLowerLimit || level == tmpUpperLimit){ tmp++; }
					if(column > tmpUpperLimit || row > tmpUpperLimit || level > tmpUpperLimit) {tmp = 0;}
					if(column < tmpLowerLimit || row < tmpLowerLimit || level < tmpLowerLimit) {tmp = 0;}
					if(tmp >= 2){
						displayCube[column][row][level] = 1;
					} else {
						displayCube[column][row][level] = 0;
					}
					tmp = 0;
				}

			}
	}
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

static ESP8266_Status ESP_StartServer(void)
{
    // Pobierz IP i ustaw tryb multiple connections
    if (ESP_SendCommand("AT+CIPMUX=1\r\n", "OK", 2000) != ESP8266_OK)
        return ESP8266_ERROR;

    // Uruchom server na porcie 80
    if (ESP_SendCommand("AT+CIPSERVER=1,80\r\n", "OK", 2000) != ESP8266_OK)
        return ESP8266_ERROR;

    USER_LOG("TCP server started on port 80");

    return ESP8266_OK;
}

void espReceiveData(){
	rxbuf[idx++] = ch;
	if (idx >= sizeof(rxbuf)-1) espReceiveGapTime = 20;
}

static void ESP_WaitForClient_And_Reply(void)
{
   rxbuf[idx] = '\0';
   if (idx == 0) return;

   char *ipd = strstr(rxbuf, "+IPD,");
   if (!ipd) return;

   int channel = 0;
   sscanf(ipd, "+IPD,%d,", &channel);

   USER_LOG("HTTP request on channel %d", channel);

   char *get_ptr = strstr(rxbuf, "GET ");
   if (get_ptr)
   {
       // szukamy "?anim=X"
       char *param = strstr(get_ptr, "anim=");
       if (param)
       {
           int value = atoi(param + 5);
           animation = value;
           animationChange = true;
           USER_LOG("anim_value updated to %d", animation);
       }
   }

   static char response[4096];
   int len = snprintf(response, sizeof(response),
       "HTTP/1.1 200 OK\r\n"
       "Content-Type: text/html\r\n"
       "Content-Length: %d\r\n"
       "Connection: close\r\n"
       "\r\n"
       "%s",
       (int)strlen(html_page),
       html_page
   );

   if (len <= 0) return;

   char cmd[32];
   snprintf(cmd, sizeof(cmd), "AT+CIPSEND=%d,%d\r\n", channel, len);

   //HAL_Delay(50);
   ESP_SendCommand(cmd, ">", 2000);

   HAL_UART_Transmit(&ESP_UART, (uint8_t*)response, len, HAL_MAX_DELAY);


   snprintf(cmd, sizeof(cmd), "AT+CIPCLOSE=%d\r\n", channel);
   ESP_SendCommand(cmd, "OK", 2000);
   idx = 0;
}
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

	 struct PulseCubePack Bounds;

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
  MX_USART2_UART_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */

  InitPortTab();
  InitPinTab();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  if (ESP_Init() != ESP8266_OK){
  	  USER_LOG("Failed to initialize... Check Debug logs");
  	  Error_Handler();
    }

  	  if (ESP_ConnectWiFi("SSID", "PASSWORD", ip_buf, sizeof(ip_buf)) != ESP8266_OK){
  		  USER_LOG("Failed to connect to wifi... Check Debug logs");
	  	  Error_Handler();
  	  }

  	if (ESP_StartServer() != ESP8266_OK) {
  	        USER_LOG("Failed to start TCP server");
  	        Error_Handler();
  	    }

  USER_LOG("HTTP server running on port 80");
  HAL_UART_Receive_IT(&ESP_UART, &ch, 1);

  while (1)
  {
	  //EdgeCube(0, CUBESIZE - 1);
	  switch(animation){

	  case 0: ClearCube(); break;
	  case 1: FullCube(); break;
	  case 2: EdgeCube(); break;
	  case 3: {
		  if(animationChange == true){
			  Bounds.lowerLimit = 0;
			  Bounds.upperLimit = CUBESIZE - 1;
			  Bounds.collapse = true;
			  Bounds.count = 4;
			  animationChange = false;
		  }
		  if (Bounds.collapse){
			  if(Bounds.lowerLimit >= ((CUBESIZE / 2) - 1) || Bounds.upperLimit <= (CUBESIZE / 2)){
				  Bounds.collapse = false;
			  }else{
				  Bounds.lowerLimit++;
				  Bounds.upperLimit--;
			  }
		  }else{
			  if(Bounds.lowerLimit <= 0 || Bounds.upperLimit >= (CUBESIZE - 1)){
				  Bounds.collapse = true;
			  } else{
				  Bounds.lowerLimit--;
				  Bounds.upperLimit++;
			  }
		  }
		  if(Bounds.count >= 6){
			  PulseCube(Bounds.lowerLimit, Bounds.upperLimit);
			  Bounds.count = 0;
		  } else {
			  Bounds.count++;
		  }
	  }
	  default: break;
	  }

	  if(espReceiveingData == true) espReceiveGapTime++;
	  if(espReceiveGapTime > 15){
		  ESP_WaitForClient_And_Reply();
		  espReceiveingData = false;
		  espReceiveGapTime = 0;
	  }
	  DrawCube();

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
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV1;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart1, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart1, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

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
  huart2.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart2, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart2, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart2) != HAL_OK)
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
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, COLUMN7_Pin|COLUMN5_Pin|LEVEL7_Pin|ROW3_Pin
                          |ROW7_Pin|OE_Pin|ROW1_Pin|ROW0_Pin
                          |COLUMN6_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, LEVEL6_Pin|LEVEL3_Pin|LEVEL2_Pin|LEVEL4_Pin
                          |LEVEL5_Pin|COLUMN0_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, LEVEL1_Pin|LEVEL0_Pin|COLUMN4_Pin|ROW5_Pin
                          |ROW4_Pin|COLUMN3_Pin|COLUMN2_Pin|ROW6_Pin
                          |ROW2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(COLUMN1_GPIO_Port, COLUMN1_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(espRST_GPIO_Port, espRST_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(espEN_GPIO_Port, espEN_Pin, GPIO_PIN_SET);

  /*Configure GPIO pins : COLUMN7_Pin COLUMN5_Pin LEVEL7_Pin ROW3_Pin
                           ROW7_Pin OE_Pin ROW1_Pin ROW0_Pin
                           espRST_Pin COLUMN6_Pin */
  GPIO_InitStruct.Pin = COLUMN7_Pin|COLUMN5_Pin|LEVEL7_Pin|ROW3_Pin
                          |ROW7_Pin|OE_Pin|ROW1_Pin|ROW0_Pin
                          |espRST_Pin|COLUMN6_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : LEVEL6_Pin LEVEL3_Pin LEVEL2_Pin LEVEL4_Pin
                           LEVEL5_Pin COLUMN0_Pin espEN_Pin */
  GPIO_InitStruct.Pin = LEVEL6_Pin|LEVEL3_Pin|LEVEL2_Pin|LEVEL4_Pin
                          |LEVEL5_Pin|COLUMN0_Pin|espEN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : LEVEL1_Pin LEVEL0_Pin COLUMN4_Pin ROW5_Pin
                           ROW4_Pin COLUMN3_Pin COLUMN2_Pin ROW6_Pin
                           ROW2_Pin */
  GPIO_InitStruct.Pin = LEVEL1_Pin|LEVEL0_Pin|COLUMN4_Pin|ROW5_Pin
                          |ROW4_Pin|COLUMN3_Pin|COLUMN2_Pin|ROW6_Pin
                          |ROW2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pin : COLUMN1_Pin */
  GPIO_InitStruct.Pin = COLUMN1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(COLUMN1_GPIO_Port, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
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
