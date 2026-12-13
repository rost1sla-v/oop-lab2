#ifndef TURN_CONTROLLER_H_
#define TURN_CONTROLLER_H_

#include "field.h"
#include "game_callbacks.h"
#include "unit_manager.h"

class TurnController {
 private:
  GameCallbacks callbacks_;

  void HandleCollision(UnitManager& units, Robot& initiator, int target_x,
                       int target_y) const;
  bool SelectTarget(Field& field, UnitManager& units, Ability& ability, int& tx,
                    int& ty) const;
  void AwardKills(UnitManager& units) const;

 public:
  void set_callbacks(const GameCallbacks& callbacks) { callbacks_ = callbacks; }
  void TryStepRobot(Field& field, UnitManager& units, Robot& robot,
                    int target_x, int target_y) const;
  void MovePlayer(Field& field, UnitManager& units, int delta_x,
                  int delta_y) const;
  void UsePlayerAbility(Field& field, UnitManager& units) const;
  void UsePlayerItem(UnitManager& units) const;
};

#endif
