#include "ButtonControl.h"

#include "stm32f4xx_hal.h"

void InitButton(void) {
  // these might already be enabled by THE CUBE, no harm in enabling again tho.
  __HAL_RCC_GPIOA_CLK_ENABLE();

  // configure PA0 as input
  GPIO_InitTypeDef ButtonConfig = {0};
  ButtonConfig.Pin = GPIO_PIN_0;
  ButtonConfig.Mode = GPIO_MODE_IT_RISING_FALLING;
  ButtonConfig.Pull = GPIO_NOPULL;
  ButtonConfig.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOA, &ButtonConfig);
  __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_0);
  HAL_NVIC_SetPriority(EXTI0_IRQn, 1, 0);
  HAL_NVIC_EnableIRQ(EXTI0_IRQn);
}

bool ReadButton(void) { return HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_SET; }
