#include "Blackjack.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "Cashier.h"
#include "LCD_Driver.h"
#include "RNGDriver.h"

static const uint16_t kPlayerCardY = 200;
static const uint16_t kDealerCardY = 50;

static const uint16_t kHitButtonX = 0;  // pixels
static const uint16_t kStandButtonX = LCD_PIXEL_WIDTH_X / 2;
static const uint16_t kButtonWidth = LCD_PIXEL_WIDTH_X / 2;
static const uint16_t kButtonHeight = LCD_PIXEL_WIDTH_X / 5;
static const uint16_t kButtonY = LCD_PIXEL_HEIGHT_Y - kButtonHeight;

static const uint16_t kMessageX = 10;
static const uint16_t kMessageY =  kPlayerCardY - 60;

static uint8_t player_score = 0;
static uint8_t dealer_score = 0;
static uint8_t player_card_count = 0;
static uint8_t dealer_card_count = 0;

static const char* dealer_hidden_card_string;

extern volatile bool return_to_home;

static STMPE811_TouchData StaticTouchData;

static uint8_t ValueLookup(uint8_t rank) {
  // LUT for card values
  static const uint8_t kRankToValue[] = {
      2,  3,  4,  5, 6, 7, 8, 9, 10,  // Cards 2 - 10
      10, 10, 10,                     // Jack, Queen, King
      11                              // Ace
  };
  if (rank >= sizeof(kRankToValue) / sizeof(kRankToValue[0])) {
    // Rank is out of bounds
    return 0;
  }
  return kRankToValue[rank];
}

const char* GetCardString(uint8_t rank) {
  static const char* kRankToString[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
  if (rank >= sizeof(kRankToString) / sizeof(kRankToString[0])) {
    return "?";
  }
  return kRankToString[rank];
}

static uint8_t DrawRandomCard(const char** out_string, uint8_t card_index, bool is_cheat_active) {
  uint32_t rank;

  if (is_cheat_active) {
    // cheat = ace + face card
    if (card_index == 0) {
      rank = 12;
    } else if (card_index == 1) {
      rank = 11;
    } else {
      rank = GetRandomWord() % 13;
    }
  } else {
    rank = GetRandomWord() % 13;
  }

  if (out_string != NULL) {
    *out_string = GetCardString(rank);
  }

  return ValueLookup((uint8_t)rank);
}

void UpdateScoreDisplay(void) {
  LCD_Draw_Rectangle_Fill(0, kPlayerCardY - 30, 150, 25, LCD_COLOR_BLACK);

  char score_str[20];
  snprintf(score_str, sizeof(score_str), "Player: %d", player_score);

  LCD_SetFont(&Font16x24);
  LCD_DisplayString(10, kPlayerCardY - 30, score_str, LCD_COLOR_WHITE);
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

void PlayBlackjack(bool is_cheat_active) {
  LCD_Clear(LCD_COLOR_BLACK);
  DrawBalance();
  if (!CanPlay()) {
    ShowInsufficientFundsScreen();
    return;
  }

  Bet();

  // Game on!
  player_score = 0;
  dealer_score = 0;
  player_card_count = 0;
  dealer_card_count = 0;

  LCD_DisplayButton(kHitButtonX, kButtonY, kButtonWidth, kButtonHeight, "HIT", LCD_COLOR_RED);
  LCD_DisplayButton(kStandButtonX, kButtonY, kButtonWidth, kButtonHeight, "STAND", LCD_COLOR_BLUE);

  const char* card_str;

  player_score += DrawRandomCard(&card_str, 0, is_cheat_active);
  LCD_DisplayCard(20 + (player_card_count * 50), kPlayerCardY, card_str, LCD_COLOR_CYAN);
  player_card_count++;

  player_score += DrawRandomCard(&card_str, 1, is_cheat_active);
  LCD_DisplayCard(20 + (player_card_count * 50), kPlayerCardY, card_str, LCD_COLOR_CYAN);
  player_card_count++;

  dealer_score += DrawRandomCard(&dealer_hidden_card_string, 0, false);
  LCD_DisplayCard(20, kDealerCardY, "?", LCD_COLOR_MAGENTA);
  dealer_card_count++;

  dealer_score += DrawRandomCard(&card_str, 1, false);
  LCD_DisplayCard(20 + (dealer_card_count * 50), kDealerCardY, card_str, LCD_COLOR_MAGENTA);
  dealer_card_count++;

  UpdateScoreDisplay();

  bool game_active = true;

  while (game_active) {
    if (return_to_home) {
      return;
    }

    if (returnTouchStateAndLocation(&StaticTouchData) == STMPE811_State_Pressed) {
      // HIT BUTTON:
      if (CheckTouchRect(&StaticTouchData, kHitButtonX, kButtonY, kButtonWidth, kButtonHeight)) {
        WaitForTouchRelease();

        player_score += DrawRandomCard(&card_str, player_card_count, false);
        LCD_DisplayCard(20 + (player_card_count * 50), kPlayerCardY, card_str, LCD_COLOR_CYAN);
        player_card_count++;
        UpdateScoreDisplay();

        if (player_score > 21) {
          LCD_DisplayString(kMessageX, kMessageY, "Bust! Dealer Wins.", LCD_COLOR_WHITE);
          game_active = false;
        }
      }

      // STAND BUTTON:
      else if (CheckTouchRect(&StaticTouchData, kStandButtonX, kButtonY, kButtonWidth, kButtonHeight)) {
        WaitForTouchRelease();
        LCD_DisplayCard(20, kDealerCardY, dealer_hidden_card_string, LCD_COLOR_MAGENTA);

        if (dealer_score > 21) {
          LCD_DisplayString(kMessageX, kMessageY, "Dealer Bust! You Win.", LCD_COLOR_WHITE);
          AddWinnings(200);
        } else if (player_score > dealer_score) {
          LCD_DisplayString(kMessageX, kMessageY, "You Win!", LCD_COLOR_WHITE);
          AddWinnings(200);
        } else if (player_score == dealer_score) {
          LCD_DisplayString(kMessageX, kMessageY, "Tie.", LCD_COLOR_WHITE);
          AddWinnings(100);
        } else {
          LCD_DisplayString(kMessageX, kMessageY, "Dealer Wins.", LCD_COLOR_WHITE);
        }
        game_active = false;
      }
    }
    HAL_Delay(50);
  }
  HAL_Delay(2000);
}
