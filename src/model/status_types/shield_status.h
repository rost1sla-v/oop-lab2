#ifndef SHIELD_STATUS_H_
#define SHIELD_STATUS_H_

#include "base_status.h"

class ShieldStatus : public BaseStatus {
 private:
  int shield_capacity_;

 public:
  explicit ShieldStatus(int capacity);

  StatusType type() const { return StatusType::kShield; }
  int ModifyIncomingDamage(int damage);
  bool TryMerge(Status& other);
  bool IsExpired() const { return shield_capacity_ <= 0; }
  std::unique_ptr<Status> Clone() const;
};

#endif
