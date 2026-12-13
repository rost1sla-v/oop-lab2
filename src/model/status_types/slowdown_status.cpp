#include "slowdown_status.h"

SlowdownStatus::SlowdownStatus(int turns) {
  remaining_turns_ = (turns > 0) ? turns : 1;
}

void SlowdownStatus::OnTurnEnd(Robot& robot) {
  if (remaining_turns_ > 0) {
    --remaining_turns_;
  }
}

bool SlowdownStatus::TryMerge(Status& other) {
  if (other.type() != StatusType::kSlowdown) {
    return false;
  }
  auto& other_slow = static_cast<SlowdownStatus&>(other);
  remaining_turns_ += other_slow.remaining_turns_;
  return true;
}

std::unique_ptr<Status> SlowdownStatus::Clone() const {
  return std::make_unique<SlowdownStatus>(remaining_turns_);
}
