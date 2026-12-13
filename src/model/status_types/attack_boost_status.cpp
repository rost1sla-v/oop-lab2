#include "attack_boost_status.h"

#include "robot.h"

AttackBoostStatus::AttackBoostStatus(int bonus_damage, int turns) {
  bonus_damage_ = (bonus_damage > 0) ? bonus_damage : 0;
  remaining_turns_ = (turns > 0) ? turns : 1;
  is_applied_ = false;
}

void AttackBoostStatus::OnApply(Robot& robot) {
  if (!is_applied_ && remaining_turns_ > 0) {
    robot.ModifyAttackDamage(bonus_damage_);
    is_applied_ = true;
  }
}

void AttackBoostStatus::OnTurnEnd(Robot& robot) {
  if (remaining_turns_ > 0) {
    --remaining_turns_;
    if (remaining_turns_ == 0 && is_applied_) {
      robot.ModifyAttackDamage(-bonus_damage_);
      is_applied_ = false;
    }
  }
}

bool AttackBoostStatus::TryMerge(Status& other) {
  if (other.type() != StatusType::kAttackBoost) {
    return false;
  }
  auto& other_boost = static_cast<AttackBoostStatus&>(other);
  remaining_turns_ += other_boost.remaining_turns_;
  return true;
}

std::unique_ptr<Status> AttackBoostStatus::Clone() const {
  return std::make_unique<AttackBoostStatus>(bonus_damage_, remaining_turns_);
}
