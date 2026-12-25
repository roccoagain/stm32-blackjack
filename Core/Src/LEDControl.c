#include "LEDControl.h"

#include "stm32f4xx_hal.h"

void InitLED(void) {
  __HAL_RCC_GPIOG_CLK_ENABLE();

  GPIO_InitTypeDef RedLedInitStruct = {0};
  RedLedInitStruct.Pin = GPIO_PIN_14;
  RedLedInitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  RedLedInitStruct.Pull = GPIO_NOPULL;
  RedLedInitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOG, &RedLedInitStruct);
  HAL_GPIO_WritePin(GPIOG, GPIO_PIN_14, GPIO_PIN_RESET);
}

void ToggleLED(void) { HAL_GPIO_TogglePin(GPIOG, GPIO_PIN_14); }

void SetLED(void) { HAL_GPIO_WritePin(GPIOG, GPIO_PIN_14, GPIO_PIN_SET); }

void ZeroLED(void) { HAL_GPIO_WritePin(GPIOG, GPIO_PIN_14, GPIO_PIN_RESET); }
