#ifndef RNG_DRIVER_H
#define RNG_DRIVER_H

#include <stdint.h>

#include "stm32f4xx_hal.h"

/// @brief Initialize the RNG peripheral.
void InitRNG(void);

/// @brief Get a random 32 bit word
/// @return Random 32 bit word.
uint32_t GetRandomWord(void);

#endif  // RNG_DRIVER_H