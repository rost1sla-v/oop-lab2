#ifndef OVERLOAD_STATUS_H_
#define OVERLOAD_STATUS_H_

#include "base_status.h"

class OverloadStatus : public BaseStatus {
 private:
  bool is_active_;

 public:
  OverloadStatus();

  StatusType type() const { return StatusType::kOverload; }
  bool CanUseAbility() const { return !is_active_; }
  void OnAbilityAttempt();
  bool TryMerge(Status& other);
  bool IsExpired() const { return !is_active_; }
  std::unique_ptr<Status> Clone() const;
};

#endif
