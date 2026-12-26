#include "TimerControl.h"

#include <stdint.h>

#include "main.h"

// note: probably important settings of note from .ioc file:
// 16 bit prescaler (PSC 16 bit value) : 0
// Counter mode                        : up
// Counter Period (ARR 16 bit value)   : 65535

// note: equation for T_out = (Arr+1)(Psc+1) / Pclk

void StartTimer(void) { HAL_TIM_Base_Start_IT(&htim6); }

void StopTimer(void) { HAL_TIM_Base_Stop_IT(&htim6); }

void ClearTimerInterrupt(void) {
  // I don't know which of these to use lol
  // __HAL_TIM_CLEAR_IT(&htim6, (uint32_t)TIM_IT_UPDATE);
  // HAL_NVIC_ClearPendingIRQ(TIM6_DAC_IRQn);
  HAL_TIM_IRQHandler(&htim6);
}

void InitTimer(void) {
  // 1ms ticks to time button ticks
  __HAL_RCC_TIM6_CLK_ENABLE();
  
  htim6.Instance = TIM6;
  // Timer (84 Mhz) / (8399 + 1) = 10 kHz tick rate
  htim6.Init.Prescaler = 8399;
  htim6.Init.CounterMode = TIM_COUNTERMODE_UP;
  // 10 khz / (9 + 1) = 1 kHz = 1 ms tick
  htim6.Init.Period = 9;
  htim6.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  
  if (HAL_TIM_Base_Init(&htim6) != HAL_OK) {
	  Error_Handler();
  }
  __HAL_TIM_CLEAR_FLAG(&htim6, (uint32_t)TIM_FLAG_UPDATE);
  HAL_NVIC_SetPriority(TIM6_DAC_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(TIM6_DAC_IRQn);
  StartTimer();
}
