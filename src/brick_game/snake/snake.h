
#ifndef S21_SNAKE_H
#define S21_SNAKE_H

#include <iostream>
#include <vector>

namespace s21 {

// Define game constants
constexpr int FIELD_HEIGHT = 20;
constexpr int FIELD_WIDTH = 10;
constexpr int INITIAL_SNAKE_LENGTH = 4;
constexpr int STEP_INTERVAL = 100;  // in milliseconds

enum class GameState { GAME_START, GAME_RUNNING, GAME_PAUSED, GAME_OVER };

enum class UserAction {
  ACTION_START,
  ACTION_PAUSE,
  ACTION_TERMINATE,
  ACTION_LEFT,
  ACTION_RIGHT,
  ACTION_UP,
  ACTION_DOWN,
  ACTION_NONE
};

struct Position {
  int x;
  int y;
  Position() : x(0), y(0) {}
  Position(int x_, int y_) : x(x_), y(y_) {}
};

class SnakeGame {
 public:
  SnakeGame();

  void userInput(UserAction action);
  void updatePresentState();
  void initializeGame();
  void renderScreen();
  bool isActive() const;
  int getScore() const;

  // These methods must be public to be called by the FSM matrix
  void startGame();
  void moveSnake();
  void setUserDirection(UserAction action);

 private:
  bool checkCollision();
  void generateFood();

  std::vector<Position> snake;
  Position food;
  GameState state;
  int score;
  bool active;
  int direction;  // 0: left, 1: right, 2: up, 3: down
};

}  // namespace s21

#endif  // S21_SNAKE_H
