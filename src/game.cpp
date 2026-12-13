#include "game.h"

#include <cstdlib>
#include <ctime>

Game::Game(int field_height, int field_width)
    : field_(field_height, field_width) {
  std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

void Game::SetCallbacks(const GameCallbacks& callbacks) {
  callbacks_ = callbacks;
  turn_controller_.set_callbacks(callbacks);
}

void Game::GrantReward(bool is_initial) {
  if (callbacks_.on_choose_ability_menu) {
    int choice = callbacks_.on_choose_ability_menu(is_initial);
    ability_factory_.ApplyReward(units_.player(), choice);
  }
}

void Game::Run(const InputManager& input) {
  generator_.Generate(field_, units_);
  units_.player().set_on_rank_up(
      [this](PlayerRobot&) { this->GrantReward(false); });
  GrantReward(true);

  while (!IsPlayerDead() && !CheckVictoryCondition()) {
    if (callbacks_.on_state_changed) {
      callbacks_.on_state_changed();
    }
    Command cmd = input.GetCommand();
    if (cmd == Command::kQuit) {
      return;
    }
    if (cmd != Command::kInvalid) {
      ProcessCommand(cmd);
    }
  }

  if (callbacks_.on_state_changed) {
    callbacks_.on_state_changed();
  }
  if (callbacks_.on_game_over) {
    callbacks_.on_game_over(CheckVictoryCondition());
  }
}

void Game::ProcessCommand(Command cmd) {
  switch (cmd) {
    case Command::kToggleRenderMode:
      if (callbacks_.on_toggle_render_mode) {
        callbacks_.on_toggle_render_mode();
      }
      break;
    case Command::kUseAbility:
      turn_controller_.UsePlayerAbility(field_, units_);
      break;
    case Command::kUseItem:
      turn_controller_.UsePlayerItem(units_);
      break;
    case Command::kMoveUp:
      MakeMove(0, -1);
      break;
    case Command::kMoveDown:
      MakeMove(0, 1);
      break;
    case Command::kMoveLeft:
      MakeMove(-1, 0);
      break;
    case Command::kMoveRight:
      MakeMove(1, 0);
      break;
    case Command::kWait:
      MakeMove(0, 0);
      break;
    default:
      break;
  }
}

bool Game::MakeMove(int delta_x, int delta_y) {
  if (IsPlayerDead() || CheckVictoryCondition()) {
    return false;
  }
  PlayerRobot& player = units_.player();
  player.status_manager().ProcessTurnStart(player);
  if (IsPlayerDead()) {
    return true;
  }

  turn_controller_.MovePlayer(field_, units_, delta_x, delta_y);
  units_.CleanDeadRobots();

  if (!CheckVictoryCondition()) {
    bot_controller_.ProcessBotTurns(field_, units_, turn_controller_);
    units_.CleanDeadRobots();
  }

  player.status_manager().ProcessTurnEnd(player);
  units_.RestoreEnergyAll();
  return true;
}
