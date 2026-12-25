#ifndef GAME_DRIVER_H
#define GAME_DRIVER_H

typedef enum {
  SCREEN_HOME = 0,
  SCREEN_BLACKJACK,
  SCREEN_ROULETTE,
} ScreenState;

void ShowScreen();

#endif  // GAME_DRIVER_H
