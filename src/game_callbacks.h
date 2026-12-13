#ifndef GAME_CALLBACKS_H_
#define GAME_CALLBACKS_H_

#include <functional>
#include <vector>

class Robot;

struct GameCallbacks {
  std::function<void()> on_state_changed;
  std::function<void(bool)> on_game_over;
  std::function<void()> on_toggle_render_mode;
  std::function<int(bool)> on_choose_ability_menu;
  std::function<int()> on_use_ability_menu;
  std::function<int()> on_use_item_menu;
  std::function<bool(const std::vector<Robot*>&, int&, int&)>
      on_select_distant_target;
  std::function<bool(int, int&, int&)> on_select_teleport_target;
};

#endif
