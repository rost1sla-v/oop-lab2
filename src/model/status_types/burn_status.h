#ifndef BURN_STATUS_H_
#define BURN_STATUS_H_

#include "base_status.h"

class BurnStatus : public BaseStatus {
 private:
  int remaining_turns_;
  int damage_per_turn_;

 public:
  BurnStatus(int turns, int damage_per_turn);

  StatusType type() const { return StatusType::kBurn; }
  void OnTurnStart(Robot& robot);
  void OnTurnEnd(Robot& robot);
  bool TryMerge(Status& other);
  bool IsExpired() const { return remaining_turns_ <= 0; }
  std::unique_ptr<Status> Clone() const;
};

#endif
