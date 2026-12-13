#include "action_menu.h"

#include <iostream>

std::string ActionMenu::GetAbilityName(AbilityType type) const {
  switch (type) {
    case AbilityType::kSquareStrike:
      return "Square Strike";
    case AbilityType::kDistantStrike:
      return "Distant Strike";
    case AbilityType::kHeal:
      return "Heal";
    default:
      return "Teleport";
  }
}

std::string ActionMenu::GetItemName(ItemType type) const {
  switch (type) {
    case ItemType::kHealingPotion:
      return "Healing Potion";
    case ItemType::kEnergyDrink:
      return "Energy Drink";
    default:
      return "Attack Booster";
  }
}

void ActionMenu::BindToGame(Game& game, Visual& visual,
                            const InputManager& input) const {
  GameCallbacks cb;
  cb.on_state_changed = [&visual, &game]() { visual.Render(game); };
  cb.on_game_over = [&visual](bool is_victory) {
    visual.ShowGameOver(is_victory);
  };
  cb.on_toggle_render_mode = [&visual]() { visual.ToggleMode(); };
  cb.on_choose_ability_menu = [this, &game, &input](bool is_initial) {
    return this->ChooseAbilityReward(game, input, is_initial);
  };
  cb.on_use_ability_menu = [this, &game, &input]() {
    return this->ChooseAbilityToUse(game, input);
  };
  cb.on_use_item_menu = [this, &game, &input]() {
    return this->ChooseItemToUse(game, input);
  };
  cb.on_select_distant_target = [this, &game, &visual, &input](
                                    const std::vector<Robot*>& targets,
                                    int& out_x, int& out_y) {
    return this->SelectDistantTarget(game, visual, input, targets, out_x,
                                     out_y);
  };
  cb.on_select_teleport_target = [this, &game, &visual, &input](
                                     int range, int& out_x, int& out_y) {
    return this->SelectTeleportTarget(game, visual, input, range, out_x, out_y);
  };
  game.SetCallbacks(cb);
}

int ActionMenu::ChooseAbilityReward(const Game& game, const InputManager& input,
                                    bool is_initial) const {
  const AbilityManager& manager = game.robot_player().ability_manager();
  AbilityType all_types[4] = {AbilityType::kSquareStrike,
                              AbilityType::kDistantStrike, AbilityType::kHeal,
                              AbilityType::kTeleport};

  std::cout
      << (is_initial
              ? "\n=== CHOOSE STARTING ABILITY ===\n"
              : "\n=== RANK UP! CHOOSE ABILITY TO UNLOCK OR UPGRADE ===\n");

  for (int i = 0; i < 4; ++i) {
    int lvl = 0;
    for (const auto& ab : manager.abilities()) {
      if (ab->type() == all_types[i]) {
        lvl = ab->level();
        break;
      }
    }
    std::cout << (i + 1) << ". " << GetAbilityName(all_types[i]) << " (" << lvl
              << ")\n";
  }
  std::cout << "Enter choice (1-4): ";
  return input.ReadChoice(1, 4);
}

int ActionMenu::ChooseAbilityToUse(const Game& game,
                                   const InputManager& input) const {
  const AbilityManager& manager = game.robot_player().ability_manager();
  std::cout << "\n=== ABILITIES ===\n";
  for (int i = 0; i < manager.size(); ++i) {
    const Ability& ab = *manager.abilities()[i];
    std::cout << (i + 1) << ". " << GetAbilityName(ab.type()) << " ("
              << ab.level() << ")\n";
  }
  std::cout << "Enter ability number (or Q to cancel): ";
  return input.ReadChoice(1, manager.size());
}

int ActionMenu::ChooseItemToUse(const Game& game,
                                const InputManager& input) const {
  const Inventory* inv = game.robot_player().inventory();
  std::cout << "\n=== INVENTORY ===\n";
  for (int i = 0; i < inv->size(); ++i) {
    std::cout << (i + 1) << ". " << GetItemName(inv->items()[i]->type())
              << "\n";
  }
  std::cout << "Enter item number (or Q to cancel): ";
  return input.ReadChoice(1, inv->size());
}

bool ActionMenu::SelectDistantTarget(Game& game, Visual& visual,
                                     const InputManager& input,
                                     const std::vector<Robot*>& targets,
                                     int& out_x, int& out_y) const {
  int selected = 0;
  while (true) {
    visual.SetHighlight(targets[selected]->x(), targets[selected]->y());
    visual.Render(game);

    std::cout << "\n=== TARGETS IN RANGE ===\n";
    for (int i = 0; i < static_cast<int>(targets.size()); ++i) {
      std::cout << (i + 1) << ". "
                << (targets[i]->is_enemy() ? "Enemy" : "Ally")
                << " [HP: " << targets[i]->current_health() << "/"
                << targets[i]->max_health() << "]\n";
    }
    std::cout << "Enter target number (1-" << targets.size()
              << "), E to confirm, or Q to cancel: ";

    char key = input.ReadActionKey();
    if (key == 'q') {
      visual.ClearOverlays();
      return false;
    }
    if (key == 'e') {
      out_x = targets[selected]->x();
      out_y = targets[selected]->y();
      visual.ClearOverlays();
      return true;
    }
    if (key >= '1' && key <= '9' &&
        (key - '1') < static_cast<int>(targets.size())) {
      selected = key - '1';
    }
  }
}

bool ActionMenu::SelectTeleportTarget(Game& game, Visual& visual,
                                      const InputManager& input, int range,
                                      int& out_x, int& out_y) const {
  int origin_x = game.robot_player().x();
  int origin_y = game.robot_player().y();
  int cur_x = origin_x;
  int cur_y = origin_y;

  while (true) {
    visual.SetTeleportOverlay(range, cur_x, cur_y);
    visual.Render(game);
    std::cout << "\nTeleport mode: W/A/S/D to move cursor [x], E to confirm, Q "
                 "to cancel: ";

    char key = input.ReadActionKey();
    if (key == 'q') {
      visual.ClearOverlays();
      return false;
    }
    if (key == 'e') {
      out_x = cur_x;
      out_y = cur_y;
      visual.ClearOverlays();
      return true;
    }

    int next_x = cur_x;
    int next_y = cur_y;
    switch (key) {
      case 'w':
        --next_y;
        break;
      case 's':
        ++next_y;
        break;
      case 'a':
        --next_x;
        break;
      case 'd':
        ++next_x;
        break;
      default:
        break;
    }

    if (game.field().GetDistance(origin_x, origin_y, next_x, next_y) <= range &&
        next_x >= 0 && next_x < game.field().width() && next_y >= 0 &&
        next_y < game.field().height()) {
      cur_x = next_x;
      cur_y = next_y;
    }
  }
}
