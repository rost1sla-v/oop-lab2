#include "action_menu.h"
#include "constants.h"
#include "game.h"
#include "input_manager.h"
#include "visual.h"

int main() {
  Game game(config::kDefaultFieldHeight, config::kDefaultFieldWidth);
  InputManager input;
  Visual visual;
  ActionMenu menu;
  menu.BindToGame(game, visual, input);
  game.Run(input);
  return 0;
}
