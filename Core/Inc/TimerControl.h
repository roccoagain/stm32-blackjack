#ifndef TIMER_CONTROL_H
#define TIMER_CONTROL_H

#include "stm32f4xx_hal.h"

extern TIM_HandleTypeDef htim6;

void StartTimer(void);

void StopTimer(void);

void ClearTimerInterrupt(void);

void InitTimer(void);

#endif /* TIMER_CONTROL_H */