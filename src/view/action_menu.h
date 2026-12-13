#ifndef ACTION_MENU_H_
#define ACTION_MENU_H_

#include <string>
#include <vector>

#include "game.h"
#include "input_manager.h"
#include "visual.h"

class ActionMenu {
 private:
  std::string GetAbilityName(AbilityType type) const;
  std::string GetItemName(ItemType type) const;

 public:
  void BindToGame(Game& game, Visual& visual, const InputManager& input) const;
  int ChooseAbilityReward(const Game& game, const InputManager& input,
                          bool is_initial) const;
  int ChooseAbilityToUse(const Game& game, const InputManager& input) const;
  int ChooseItemToUse(const Game& game, const InputManager& input) const;
  bool SelectDistantTarget(Game& game, Visual& visual,
                           const InputManager& input,
                           const std::vector<Robot*>& targets, int& out_x,
                           int& out_y) const;
  bool SelectTeleportTarget(Game& game, Visual& visual,
                            const InputManager& input, int range, int& out_x,
                            int& out_y) const;
};

#endif
