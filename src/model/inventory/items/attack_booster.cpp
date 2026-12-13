#include "attack_booster.h"

#include "attack_boost_status.h"
#include "robot.h"

AttackBooster::AttackBooster(int bonus_damage, int duration_turns) {
  bonus_damage_ = (bonus_damage > 0) ? bonus_damage : 1;
  duration_turns_ = (duration_turns > 0) ? duration_turns : 1;
}

void AttackBooster::Use(Robot& robot) {
  robot.AddStatus(
      std::make_unique<AttackBoostStatus>(bonus_damage_, duration_turns_));
}

std::unique_ptr<Item> AttackBooster::Clone() const {
  return std::make_unique<AttackBooster>(bonus_damage_, duration_turns_);
}
