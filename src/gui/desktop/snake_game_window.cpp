#include "snake_game_window.h"

#include <cairomm/context.h>
#include <gdk/gdkkeysyms.h>
#include <glibmm/main.h>  // Include for timeout functions

#include <fstream>  // Added for file I/O

namespace s21 {

SnakeGameWindow::SnakeGameWindow() {
  set_title("Snake Game");
  set_default_size(FIELD_WIDTH * 20, FIELD_HEIGHT * 20);
  add_events(Gdk::KEY_PRESS_MASK);

  // Initialize game state
  int startX = (FIELD_WIDTH / 2) * 20;
  int startY = (FIELD_HEIGHT / 2) * 20;
  for (int i = 0; i < INITIAL_SNAKE_LENGTH; ++i) {
    snake.push_back({startX - i * 20, startY});
  }
  direction = Direction::RIGHT;
  food = {FIELD_WIDTH * 10, FIELD_HEIGHT * 10};

  // Connect the game loop to a timer
  timer_connection = Glib::signal_timeout().connect(
      sigc::mem_fun(*this, &SnakeGameWindow::game_loop), STEP_INTERVAL);
}

bool SnakeGameWindow::on_draw(const Cairo::RefPtr<Cairo::Context>& cr) {
  Gtk::Allocation allocation = get_allocation();
  const int width = allocation.get_width();
  const int height = allocation.get_height();

  // Draw background
  cr->set_source_rgb(0.0, 0.0, 0.0);  // Black background
  cr->rectangle(0, 0, width, height);
  cr->fill();

  // Draw snake
  cr->set_source_rgb(0.0, 1.0, 0.0);  // Green snake
  for (const auto& part : snake) {
    cr->rectangle(part.x, part.y, 10, 10);  // Each snake part's size
    cr->fill();
  }

  // Draw food
  cr->set_source_rgb(1.0, 0.0, 0.0);      // Red food
  cr->rectangle(food.x, food.y, 10, 10);  // Food size
  cr->fill();

  // Draw score and level
  cr->set_source_rgb(1.0, 1.0, 1.0);  // White text
  cr->select_font_face("Sans", Cairo::FONT_SLANT_NORMAL,
                       Cairo::FONT_WEIGHT_BOLD);
  cr->set_font_size((FIELD_HEIGHT * FIELD_WIDTH) / 20 + 2);
  cr->move_to(10, 30);

  std::ifstream record_file("snake_data.txt");
  int record_score = 0;
  if (record_file.is_open()) {
    record_file >> record_score;
    record_file.close();
  }

  cr->show_text("Score: " + std::to_string(score) +
                "  Level: " + std::to_string(level) +
                "  Record: " + std::to_string(record_score));

  if (win_state) {
    cr->set_source_rgb(0.0, 1.0, 0.0);  // Green text
    cr->set_font_size((FIELD_HEIGHT * FIELD_WIDTH) / 15);
    cr->move_to(FIELD_WIDTH * 8, FIELD_HEIGHT * 10);
    cr->show_text("WIN!");
  }

  return true;
}

bool SnakeGameWindow::on_key_release_event(GdkEventKey* event) {
  if (event->keyval == GDK_KEY_e || event->keyval == GDK_KEY_E) {
    if (speed_boosted) {
      speed_boosted = false;
      step_interval = base_interval;
      if (timer_connection.connected()) {
        timer_connection.disconnect();
      }
      timer_connection = Glib::signal_timeout().connect(
          sigc::mem_fun(*this, &SnakeGameWindow::game_loop), step_interval);
    }
  }
  return true;
}

bool SnakeGameWindow::on_key_press_event(GdkEventKey* event) {
  switch (event->keyval) {
    case GDK_KEY_w:
    case GDK_KEY_W:
      if (direction != Direction::DOWN) direction = Direction::UP;
      break;
    case GDK_KEY_a:
    case GDK_KEY_A:
      if (direction != Direction::RIGHT) direction = Direction::LEFT;
      break;
    case GDK_KEY_s:
    case GDK_KEY_S:
      if (direction != Direction::UP) direction = Direction::DOWN;
      break;
    case GDK_KEY_d:
    case GDK_KEY_D:
      if (direction != Direction::LEFT) direction = Direction::RIGHT;
      break;
    case GDK_KEY_e:
    case GDK_KEY_E:
      if (!speed_boosted) {
        speed_boosted = true;
        base_interval = step_interval;
        step_interval = std::max(
            30,
            static_cast<int>(step_interval * 0.001));  // Increase speed by 10%
        if (timer_connection.connected()) {
          timer_connection.disconnect();
        }
        timer_connection = Glib::signal_timeout().connect(
            sigc::mem_fun(*this, &SnakeGameWindow::game_loop), step_interval);
      }
      break;
    case GDK_KEY_q:
    case GDK_KEY_Q:
      hide();
      break;
  }
  return true;
}

bool SnakeGameWindow::game_loop() {
  moveSnake();
  checkCollision();
  queue_draw();  // Redraw the window
  return true;   // Continue the timeout events
}

void SnakeGameWindow::moveSnake() {
  // Calculate new head position based on direction
  Position newHead = snake.front();
  switch (direction) {
    case Direction::LEFT:
      newHead.x -= 10;
      break;
    case Direction::RIGHT:
      newHead.x += 10;
      break;
    case Direction::UP:
      newHead.y -= 10;
      break;
    case Direction::DOWN:
      newHead.y += 10;
      break;
  }
  snake.push_front(newHead);
  snake.pop_back();  // Remove the tail
}

int SnakeGameWindow::getMaxScore() {
  std::ifstream file("snake_data.txt");
  int maxScore = 0;
  if (file.is_open()) {
    file >> maxScore;
    file.close();
  }
  return maxScore;
}

void SnakeGameWindow::updateMaxScore() {
  int currentMax = getMaxScore();
  if (score > currentMax) {
    std::ofstream file("snake_data.txt");
    if (file.is_open()) {
      file << score;
      file.close();
    }
  }
}

void SnakeGameWindow::checkCollision() {
  Position head = snake.front();

  // Check win condition
  if (score >= 166) {
    win_state = true;
    gameOver();
    return;
  }

  // Check wall collision
  if (head.x < 0 || head.x >= FIELD_WIDTH * 24 || head.y < 0 ||
      head.y >= FIELD_HEIGHT * 24) {
    gameOver();
    return;
  }

  // Check self collision
  auto it = std::next(snake.begin());
  while (it != snake.end()) {
    if (head.x == it->x && head.y == it->y) {
      gameOver();
      return;
    }
    ++it;
  }

  // Check collision with food
  if (head.x == food.x && head.y == food.y) {
    // Increase snake size and score
    snake.push_back(snake.back());
    score += 1;

    // Increase level every 5 points up to level 10
    if (score % 5 == 0 && level < 10) {
      level++;
      // Stop current timer
      Glib::signal_idle().connect_once([this]() {
        step_interval =
            STEP_INTERVAL /
            (0.5 + (level - 1) * 0.0001);  // level-based speed increasement
        // Reconnect timer with new interval
        Glib::signal_timeout().connect(
            sigc::mem_fun(*this, &SnakeGameWindow::game_loop), step_interval);
      });
    }

    // Generate new food position
    food = Position((rand() % FIELD_WIDTH) * 20, (rand() % FIELD_HEIGHT) * 20);
  }
}

}  // namespace s21