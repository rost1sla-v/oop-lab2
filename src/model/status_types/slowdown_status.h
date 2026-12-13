#ifndef SLOWDOWN_STATUS_H_
#define SLOWDOWN_STATUS_H_

#include "base_status.h"

class SlowdownStatus : public BaseStatus {
 private:
  int remaining_turns_;

 public:
  explicit SlowdownStatus(int turns);

  StatusType type() const { return StatusType::kSlowdown; }
  void OnTurnEnd(Robot& robot);
  bool CanMove() const { return remaining_turns_ <= 0; }
  bool TryMerge(Status& other);
  bool IsExpired() const { return remaining_turns_ <= 0; }
  std::unique_ptr<Status> Clone() const;
};

#endif
