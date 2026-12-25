# STM32 Blackjack

A touchscreen blackjack game for the STM32F429I Discovery board, written in C with ST's HAL. Bet from a running balance, tap HIT or STAND on the LCD, and play against the dealer.

## How it works

- **Random cards:** a small register-level driver for the hardware random number generator, with recovery from seed and clock errors (`RNGDriver.c`).
- **Button:** the USER button triggers an EXTI interrupt on both edges, and a 1 ms TIM6 tick measures how long it was held. A short press returns to the home screen.
- **Hidden cheat:** hold for 1 second, hold for 2 seconds, then tap. A state machine in the interrupt handler recognizes the sequence, lights the red LED and deals an ace and a king on the next hand.
- **Touch input:** polled and debounced by waiting for a stable release.

## Code

| File | Purpose |
|---|---|
| `GameDriver.c` | Screen flow, home screen, button and timer interrupts |
| `Blackjack.c` | Dealing, scoring and the hit/stand loop |
| `Cashier.c` | Balance and bets |
| `RNGDriver.c` | Hardware random number generator |
| `ButtonControl.c`, `TimerControl.c`, `LEDControl.c` | Board I/O |

These are in `Core/Src/`.

## Simplified rules

Aces always count as 11, the dealer doesn't draw extra cards, and every bet is $100. The Roulette button on the home screen is a placeholder.

## Building

Import the folder into STM32CubeIDE as an existing project. The program enables semihosting at startup, so run it with a debugger attached.

## Credits

The files in the table above are my work, along with the text, button, card and rectangle drawing and touch hit-test helpers I added to `LCD_Driver.c`. The project started from a provided LCD and touchscreen template. Its LCD, touch and SDRAM drivers are by the authors named in those files, and the STM32 HAL and CMSIS keep their original licenses.
