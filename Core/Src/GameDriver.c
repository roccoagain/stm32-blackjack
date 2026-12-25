#include "GameDriver.h"

#include "Blackjack.h"
#include "ButtonControl.h"
#include "Cashier.h"
#include "LCD_Driver.h"
#include "LEDControl.h"
#include "TimerControl.h"

// private constants for screen layout
static const uint16_t kTitleX = LCD_PIXEL_WIDTH_X / 2 - 50;
static const uint16_t kTitleY = LCD_PIXEL_HEIGHT_Y / 2;

static const uint16_t kHomeScreenBlackjackX = 0;
static const uint16_t kHomeScreenRouletteX = LCD_PIXEL_WIDTH_X / 2;
static const uint16_t kButtonWidth = LCD_PIXEL_WIDTH_X / 2;
static const uint16_t kButtonHeight = LCD_PIXEL_WIDTH_X / 5;
static const uint16_t kHomeScreenGamesY = LCD_PIXEL_HEIGHT_Y - kButtonHeight;

static const uint32_t kCheatFirstHoldMs = 1000u;   // 1 second
static const uint32_t kCheatSecondHoldMs = 2000u;  // 2 seconds
static const uint32_t kCheatTapWindowMs = 2000u;   // 2 second to tap before state machine resets

enum CheatState {
  kIdle = 0,
  kFirst,   // after successful 1 second hold
  kSecond,  // after successful 2 second hold
};
volatile static uint8_t current_state = kIdle;
volatile static uint32_t ms_counter = 0;
static uint32_t press_start_ms = 0;
static bool last_button = false;

static STMPE811_TouchData StaticTouchData;

volatile bool return_to_home = false;
volatile static bool cheat_active = false;

static volatile ScreenState current_screen = SCREEN_HOME;

void TIM6_DAC_IRQHandler(void) {
  // the timer interrupt is every 1ms, increment the ms counter
  ms_counter++;
  ClearTimerInterrupt();
}

void EXTI0_IRQHandler(void) {
  __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_0);

  uint32_t now = ms_counter;
  bool current_button = ReadButton();

  if (current_button && !last_button) {
    // positive edge
    press_start_ms = now;
  } else if (!current_button && last_button) {
    // negative edge
    uint32_t hold = now - press_start_ms;

    switch (current_state) {
      case kIdle:
        if (hold >= kCheatFirstHoldMs) {
          current_state = kFirst;
        } else {
          // Default button behavior is to just return home
          return_to_home = true;
        }
        break;

      case kFirst:
        if (hold >= kCheatSecondHoldMs) {
          current_state = kSecond;
        } else {
          current_state = kIdle;
        }
        break;

      case kSecond:
        if (hold <= kCheatTapWindowMs) {
          cheat_active = !cheat_active;
          SetLED();
        }
        current_state = kIdle;
        break;

      default:
        current_state = kIdle;
        break;
    }
  }
  // catch last_button up to current current_button
  last_button = current_button;
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_0);
}

static void WaitForTouchRelease() {
  while (returnTouchStateAndLocation(&StaticTouchData) == STMPE811_State_Pressed) {
    HAL_Delay(10);
  }

  // debounce
  uint32_t stable_ms = 0;
  while (stable_ms < 100) {
    if (returnTouchStateAndLocation(&StaticTouchData) == STMPE811_State_Pressed) {
      // restart the debounce if finger came back down
      while (returnTouchStateAndLocation(&StaticTouchData) == STMPE811_State_Pressed) {
        HAL_Delay(10);
      }
      stable_ms = 0;
    } else {
      // chunk in 10ms increments
      HAL_Delay(10);
      stable_ms += 10;
    }
  }
}

static bool CheckHomeButtonPressed(void) {
  if (return_to_home) {
    return_to_home = false;
    return true;
  }
  return false;
}

static void DrawHomeScreen(void) {
  LCD_Clear(LCD_COLOR_BLACK);
  DrawBalance();
  LCD_SetFont(&Font16x24);
  LCD_DisplayString(kTitleX, kTitleY, "Casino", LCD_COLOR_WHITE);

  LCD_DisplayButton(kHomeScreenBlackjackX, kHomeScreenGamesY, kButtonWidth, kButtonHeight, "Blackjack", LCD_COLOR_RED);
  LCD_DisplayButton(kHomeScreenRouletteX, kHomeScreenGamesY, kButtonWidth, kButtonHeight, "Roulette", LCD_COLOR_BLUE);
}

static ScreenState PollHomeScreenTouch(void) {
  while (1) {
    if (CheckHomeButtonPressed()) {
      return SCREEN_HOME;
    }

    if (returnTouchStateAndLocation(&StaticTouchData) == STMPE811_State_Pressed) {
      if (CheckTouchRect(&StaticTouchData, kHomeScreenBlackjackX, kHomeScreenGamesY, kButtonWidth, kButtonHeight)) {
        WaitForTouchRelease();
        return SCREEN_BLACKJACK;
      }

      if (CheckTouchRect(&StaticTouchData, kHomeScreenRouletteX, kHomeScreenGamesY, kButtonWidth, kButtonHeight)) {
        WaitForTouchRelease();
        return SCREEN_ROULETTE;
      }
    }
    HAL_Delay(10);
  }
}

static void DrawRouletteScreen(void) {
  LCD_Clear(LCD_COLOR_BLUE);
  LCD_SetFont(&Font16x24);
  LCD_DisplayString(kTitleX, kTitleY, "Roulette WIP", LCD_COLOR_WHITE);
  DrawBalance();
}

void ShowScreen() {
  while (1) {
    if (CheckHomeButtonPressed()) {
      current_screen = SCREEN_HOME;
    }

    switch (current_screen) {
      case SCREEN_HOME:
        WaitForTouchRelease();
        DrawHomeScreen();
        current_screen = PollHomeScreenTouch();
        break;

      case SCREEN_BLACKJACK:
        WaitForTouchRelease();
        PlayBlackjack(cheat_active);
        if (cheat_active) {
          cheat_active = false;
          ZeroLED();
        }
        current_screen = SCREEN_HOME;
        break;

      case SCREEN_ROULETTE:
        WaitForTouchRelease();
        DrawRouletteScreen();
        HAL_Delay(1000);
        current_screen = SCREEN_HOME;
        break;

      default:
        current_screen = SCREEN_HOME;
        break;
    }
  }
}
