#include <gtkmm/application.h>

#include "gui/desktop/snake_game_window.h"

int main(int argc, char *argv[]) {
  auto app = Gtk::Application::create(argc, argv, "org.gtkmm.example");

  s21::SnakeGameWindow window;
  window.set_default_size(s21::FIELD_WIDTH * 20, s21::FIELD_HEIGHT * 20);

  return app->run(window);
}
