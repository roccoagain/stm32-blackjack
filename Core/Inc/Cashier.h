#ifndef CASHIER_H
#define CASHIER_H

#include <stdbool.h>

#include <stdint.h>

// Functions to handle the balance and betting

/// @brief Draws the current balance to the top of the screen.
void DrawBalance();

/// @brief Deducts kDefaultBet from the balance
void Bet(void);

/// @brief Adds total payout to the current balance
/// @param amount Amount to add.
void AddWinnings(uint32_t amount);

/// @brief Resets the balance to the starting amount.
void ResetBalance();

/// @brief Gets the current balance.
/// @return Current balance amount.
uint32_t GetBalance();

/// @brief Checks whether the player can play (has enough balance for default
/// bet).
/// @return true if the player can play, false otherwise.
bool CanPlay();

/// @brief Displays an insufficient funds message.
void ShowInsufficientFundsScreen();

#endif  // CASHIER_H
