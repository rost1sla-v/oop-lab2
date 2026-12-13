#ifndef BASE_STATUS_H_
#define BASE_STATUS_H_

#include "status.h"

class BaseStatus : public Status {
 public:
  void OnApply(Robot& robot) {}
  void OnTurnStart(Robot& robot) {}
  void OnTurnEnd(Robot& robot) {}
  int ModifyIncomingDamage(int damage) { return damage; }
  bool CanMove() const { return true; }
  bool CanUseAbility() const { return true; }
  void OnAbilityAttempt() {}
};

#endif
