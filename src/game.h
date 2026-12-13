#ifndef GAME_H_
#define GAME_H_

#include "ability_factory.h"
#include "bot_controller.h"
#include "command.h"
#include "field.h"
#include "game_callbacks.h"
#include "input_manager.h"
#include "level_generator.h"
#include "turn_controller.h"
#include "unit_manager.h"

class Game {
 private:
  Field field_;
  UnitManager units_;
  LevelGenerator generator_;
  AbilityFactory ability_factory_;
  TurnController turn_controller_;
  BotController bot_controller_;
  GameCallbacks callbacks_;

  void GrantReward(bool is_initial);
  void ProcessCommand(Command cmd);
  bool MakeMove(int delta_x, int delta_y);

 public:
  Game(int field_height, int field_width);

  void SetCallbacks(const GameCallbacks& callbacks);
  void Run(const InputManager& input);

  const Field& field() const { return field_; }
  UnitManager& units() { return units_; }
  const UnitManager& units() const { return units_; }
  PlayerRobot& robot_player() { return units_.player(); }
  const PlayerRobot& robot_player() const { return units_.player(); }
  bool IsPlayerDead() const { return units_.player().current_health() <= 0; }
  bool CheckVictoryCondition() const { return units_.CheckVictoryCondition(); }
};

#endif
