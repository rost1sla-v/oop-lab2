#include "shield_status.h"

ShieldStatus::ShieldStatus(int capacity) {
  shield_capacity_ = (capacity > 0) ? capacity : 0;
}

int ShieldStatus::ModifyIncomingDamage(int damage) {
  if (damage <= 0 || shield_capacity_ <= 0) {
    return damage;
  }
  if (damage <= shield_capacity_) {
    shield_capacity_ -= damage;
    return 0;
  }
  int remaining_damage = damage - shield_capacity_;
  shield_capacity_ = 0;
  return remaining_damage;
}

bool ShieldStatus::TryMerge(Status& other) {
  if (other.type() != StatusType::kShield) {
    return false;
  }
  auto& other_shield = static_cast<ShieldStatus&>(other);
  shield_capacity_ += other_shield.shield_capacity_;
  return true;
}

std::unique_ptr<Status> ShieldStatus::Clone() const {
  return std::make_unique<ShieldStatus>(shield_capacity_);
}
