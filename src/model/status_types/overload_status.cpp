#include "overload_status.h"

OverloadStatus::OverloadStatus() { is_active_ = true; }

void OverloadStatus::OnAbilityAttempt() { is_active_ = false; }

bool OverloadStatus::TryMerge(Status& other) {
  return other.type() == StatusType::kOverload;
}

std::unique_ptr<Status> OverloadStatus::Clone() const {
  return std::make_unique<OverloadStatus>();
}
