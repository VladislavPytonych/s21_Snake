
#include "../brick_game/snake/snake.h"

#include <gtest/gtest.h>

class SnakeGameTest : public ::testing::Test {
 protected:
  s21::SnakeGame game;

  void SetUp() override { game.initializeGame(); }
};

TEST_F(SnakeGameTest, InitialState) {
  EXPECT_EQ(game.getScore(), 0);
  EXPECT_TRUE(game.isActive());
}

TEST_F(SnakeGameTest, StartGame) {
  game.startGame();
  game.updatePresentState();
  EXPECT_TRUE(game.isActive());
}

TEST_F(SnakeGameTest, BasicMovement) {
  game.startGame();
  game.userInput(s21::UserAction::ACTION_RIGHT);
  game.updatePresentState();
  EXPECT_TRUE(game.isActive());
}

TEST_F(SnakeGameTest, WallCollision) {
  game.startGame();
  // Force collision with right wall
  for (int i = 0; i < s21::FIELD_WIDTH + 1; i++) {
    game.userInput(s21::UserAction::ACTION_RIGHT);
    game.updatePresentState();
  }
  EXPECT_FALSE(game.isActive());
}

TEST_F(SnakeGameTest, LeftWallCollision) {
  game.startGame();
  // Force collision with left wall
  for (int i = 0; i < s21::FIELD_WIDTH + 1; i++) {
    game.userInput(s21::UserAction::ACTION_LEFT);
    game.updatePresentState();
  }
  EXPECT_FALSE(game.isActive());
}

TEST_F(SnakeGameTest, TopWallCollision) {
  game.startGame();
  // Force collision with top wall
  for (int i = 0; i < s21::FIELD_HEIGHT + 1; i++) {
    game.userInput(s21::UserAction::ACTION_UP);
    game.updatePresentState();
  }
  EXPECT_FALSE(game.isActive());
}

TEST_F(SnakeGameTest, BottomWallCollision) {
  game.startGame();
  // Force collision with bottom wall
  for (int i = 0; i < s21::FIELD_HEIGHT + 1; i++) {
    game.userInput(s21::UserAction::ACTION_DOWN);
    game.updatePresentState();
  }
  EXPECT_FALSE(game.isActive());
}

TEST_F(SnakeGameTest, DirectionChanges) {
  game.startGame();

  game.userInput(s21::UserAction::ACTION_UP);
  game.updatePresentState();
  EXPECT_TRUE(game.isActive());

  game.userInput(s21::UserAction::ACTION_RIGHT);
  game.updatePresentState();
  EXPECT_TRUE(game.isActive());

  game.userInput(s21::UserAction::ACTION_DOWN);
  game.updatePresentState();
  EXPECT_TRUE(game.isActive());

  game.userInput(s21::UserAction::ACTION_LEFT);
  game.updatePresentState();
  EXPECT_TRUE(game.isActive());
}

TEST_F(SnakeGameTest, GameScoring) {
  game.startGame();
  int initialScore = game.getScore();
  EXPECT_EQ(initialScore, 0);
}

TEST_F(SnakeGameTest, GamePause) {
  game.startGame();
  game.userInput(s21::UserAction::ACTION_PAUSE);
  EXPECT_TRUE(game.isActive());
}

TEST_F(SnakeGameTest, GameRestart) {
  game.startGame();
  game.userInput(s21::UserAction::ACTION_START);
  game.updatePresentState();
  EXPECT_TRUE(game.isActive());
  EXPECT_EQ(game.getScore(), 0);
}

TEST_F(SnakeGameTest, InvalidDirectionChange) {
  game.startGame();
  game.userInput(s21::UserAction::ACTION_RIGHT);
  game.updatePresentState();
  game.userInput(s21::UserAction::ACTION_LEFT);  // Should not affect the snake
  game.updatePresentState();
  EXPECT_FALSE(game.isActive());
}

TEST_F(SnakeGameTest, MultipleStateUpdates) {
  game.startGame();
  for (int i = 0; i < 4; i++) {
    game.updatePresentState();
    EXPECT_TRUE(game.isActive());
  }
}

int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
