
#include "brick_game/tetris/tetris.h"
#include "gui/cli/cli.h"

int main() {
  srand(time(NULL));
  StartGUI();
  GameCycle();
  StopGUI();
  return 0;
}
