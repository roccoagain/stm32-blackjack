#include "RNGDriver.h"

void InitRNG(void) {
  RCC->AHB2ENR |= RCC_AHB2ENR_RNGEN;  // enable clock
  RNG->CR |= RNG_CR_RNGEN;            // enable peripheral
}

uint32_t GetRandomWord(void) {
  // wait until data is ready
  while ((RNG->SR & RNG_SR_DRDY) == 0) {
    // check for errors (manual 24.3.2)
    if (RNG->SR & (RNG_SR_SEIS | RNG_SR_CEIS)) {
      // clear error flag
      RNG->SR &= ~(RNG_SR_SEIS | RNG_SR_CEIS);

      // reset peripheral
      RNG->CR &= ~RNG_CR_RNGEN;
      RNG->CR |= RNG_CR_RNGEN;
    }
  }

  return RNG->DR;
}