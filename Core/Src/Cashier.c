#include "Cashier.h"

#include <stdio.h>

#include "LCD_Driver.h"

// Game logic
static const uint32_t kStartingBalance = 500;  // dollars
static const uint32_t kDefaultBet = 100;       // dollars

// UI layout
static const uint16_t kBalanceBoxHeight = 30;  // pixels
static const uint16_t kTextPaddingX = 15;      // pixels
static const uint16_t kTextPaddingY = 5;       // pixels
static const uint16_t kValueOffsetX = 150;

static uint32_t current_balance = kStartingBalance;

void DrawBalance() {
  // Banner across the top for balance
  LCD_Draw_Rectangle_Fill(0, 0, LCD_PIXEL_WIDTH_X, kBalanceBoxHeight, LCD_COLOR_WHITE);

  LCD_SetFont(&Font16x24);
  LCD_DisplayString(kTextPaddingX, kTextPaddingY, "Balance:", LCD_COLOR_BLACK);

  char balance_string[20];
  snprintf(balance_string, sizeof(balance_string), "$%lu", current_balance);

  LCD_DisplayString(kValueOffsetX, kTextPaddingY, balance_string, LCD_COLOR_RED);
}

void Bet(void) {
  if (current_balance < kDefaultBet) {
    return;
  }
  current_balance -= kDefaultBet;
  DrawBalance();
}

void AddWinnings(uint32_t amount) {
  current_balance += amount;
  DrawBalance();
}

void ResetBalance() {
  current_balance = kStartingBalance;
  DrawBalance();
}

uint32_t GetBalance() { return current_balance; }

bool CanPlay() { return current_balance >= kDefaultBet; }

void ShowInsufficientFundsScreen() {
  LCD_Clear(LCD_COLOR_RED);
  LCD_SetFont(&Font16x24);
  LCD_DisplayString(10, 150, "Insufficient Funds", LCD_COLOR_BLACK);
  LCD_DisplayString(10, 170, "(You lost it all)", LCD_COLOR_BLACK);
  HAL_Delay(2000);
}
