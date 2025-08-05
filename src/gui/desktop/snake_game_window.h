
#ifndef SNAKE_GAME_WINDOW_H
#define SNAKE_GAME_WINDOW_H

#include <glibmm/main.h>
#include <gtkmm/window.h>

#include <deque>

#include "../../brick_game/snake/snake.h"

namespace s21 {

// Define directions
enum class Direction { LEFT, RIGHT, UP, DOWN };

class SnakeGameWindow : public Gtk::Window {
 public:
  SnakeGameWindow();

 protected:
  bool on_draw(const Cairo::RefPtr<Cairo::Context>& cr) override;
  bool on_key_press_event(GdkEventKey* event) override;
  bool on_key_release_event(GdkEventKey* event) override;

  void gameOver() {
    updateMaxScore();
    Glib::signal_timeout().connect_once(
        sigc::mem_fun(*this, &Gtk::Window::hide), 100);
  }

 private:
  bool game_loop();
  void moveSnake();
  void checkCollision();
  void updateMaxScore();
  int getMaxScore();

  std::deque<Position> snake;
  Position food;
  Direction direction;
  int score = 0;
  int level = 1;
  int step_interval = STEP_INTERVAL;
  int base_interval = STEP_INTERVAL;
  bool speed_boosted = false;
  bool win_state = false;
  sigc::connection timer_connection;
};

}  // namespace s21

#endif  // SNAKE_GAME_WINDOW_H
