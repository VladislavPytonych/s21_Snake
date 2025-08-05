#include "snake.h"

#include <unistd.h>  // For usleep

#include <cstdlib>

namespace s21 {

// FSM Matrix
typedef void (SnakeGame::*funcPointer)();
static funcPointer FSM_Matrix[4][7] = {
    {&SnakeGame::startGame, nullptr, nullptr, nullptr, nullptr, nullptr,
     nullptr},
    {nullptr, nullptr, nullptr, &SnakeGame::moveSnake, &SnakeGame::moveSnake,
     &SnakeGame::moveSnake, &SnakeGame::moveSnake},
    {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr},
    {&SnakeGame::startGame, nullptr, nullptr, nullptr, nullptr, nullptr,
     nullptr}};

SnakeGame::SnakeGame() { initializeGame(); }

void SnakeGame::initializeGame() {
  state = GameState::GAME_START;
  direction = 1;  // starts moving to the right
  score = 0;
  active = true;

  snake.clear();
  for (int i = 0; i < INITIAL_SNAKE_LENGTH; ++i) {
    snake.push_back({FIELD_WIDTH / 2 - i, FIELD_HEIGHT / 2});
  }
  generateFood();
}

void SnakeGame::startGame() { state = GameState::GAME_RUNNING; }

void SnakeGame::setUserDirection(UserAction action) {
  switch (action) {
    case UserAction::ACTION_LEFT:
      direction = 0;
      break;
    case UserAction::ACTION_RIGHT:
      direction = 1;
      break;
    case UserAction::ACTION_UP:
      direction = 2;
      break;
    case UserAction::ACTION_DOWN:
      direction = 3;
      break;
    default:
      break;
  }
}

void SnakeGame::moveSnake() {
  Position nextPos = snake[0];
  switch (direction) {
    case 0:
      nextPos.x -= 1;
      break;  // left
    case 1:
      nextPos.x += 1;
      break;  // right
    case 2:
      nextPos.y -= 1;
      break;  // up
    case 3:
      nextPos.y += 1;
      break;  // down
  }
  snake.insert(snake.begin(), nextPos);

  if (checkCollision()) {
    state = GameState::GAME_OVER;
    active = false;  // Add this line
  } else {
    if (nextPos.x == food.x && nextPos.y == food.y) {
      score += 10;
      generateFood();
    } else {
      snake.pop_back();
    }
  }
}

bool SnakeGame::checkCollision() {
  Position head = snake[0];

  if (head.x < 0 || head.x >= FIELD_WIDTH || head.y < 0 ||
      head.y >= FIELD_HEIGHT) {
    return true;
  }

  for (size_t i = 1; i < snake.size(); ++i) {
    if (head.x == snake[i].x && head.y == snake[i].y) {
      return true;
    }
  }

  return false;
}

void SnakeGame::generateFood() {
  food.x = rand() % FIELD_WIDTH;
  food.y = rand() % FIELD_HEIGHT;
}

void SnakeGame::userInput(UserAction action) {
  funcPointer func =
      FSM_Matrix[static_cast<int>(state)][static_cast<int>(action)];
  if (func) {
    if (action == UserAction::ACTION_LEFT ||
        action == UserAction::ACTION_RIGHT || action == UserAction::ACTION_UP ||
        action == UserAction::ACTION_DOWN) {
      setUserDirection(action);
    }
    (this->*func)();
  }
}

void SnakeGame::updatePresentState() {
  if (state == GameState::GAME_RUNNING) {
    moveSnake();
  }
}

void SnakeGame::renderScreen() {
  system("clear");

  for (int y = 0; y < FIELD_HEIGHT; ++y) {
    for (int x = 0; x < FIELD_WIDTH; ++x) {
      bool isSnakePart = false;
      for (const auto& part : snake) {
        if (part.x == x && part.y == y) {
          isSnakePart = true;
          break;
        }
      }
      if (isSnakePart) {
        std::cout << "#";
      } else if (food.x == x && food.y == y) {
        std::cout << "*";
      } else {
        std::cout << ".";
      }
    }
    std::cout << std::endl;
  }

  std::cout << "Score: " << score << std::endl;
}

bool SnakeGame::isActive() const { return active; }

int SnakeGame::getScore() const { return score; }

}  // namespace s21