#include "burn_status.h"

#include "robot.h"

BurnStatus::BurnStatus(int turns, int damage_per_turn) {
  remaining_turns_ = (turns > 0) ? turns : 1;
  damage_per_turn_ = (damage_per_turn > 0) ? damage_per_turn : 1;
}

void BurnStatus::OnTurnStart(Robot& robot) {
  if (remaining_turns_ > 0) {
    robot.TakeDamage(damage_per_turn_);
  }
}

void BurnStatus::OnTurnEnd(Robot& robot) {
  if (remaining_turns_ > 0) {
    --remaining_turns_;
  }
}

bool BurnStatus::TryMerge(Status& other) {
  if (other.type() != StatusType::kBurn) {
    return false;
  }
  auto& other_burn = static_cast<BurnStatus&>(other);
  remaining_turns_ += other_burn.remaining_turns_;
  return true;
}

std::unique_ptr<Status> BurnStatus::Clone() const {
  return std::make_unique<BurnStatus>(remaining_turns_, damage_per_turn_);
}
