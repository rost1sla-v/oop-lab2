#ifndef ATTACK_BOOST_STATUS_H_
#define ATTACK_BOOST_STATUS_H_

#include "base_status.h"

class AttackBoostStatus : public BaseStatus {
 private:
  int bonus_damage_;
  int remaining_turns_;
  bool is_applied_;

 public:
  AttackBoostStatus(int bonus_damage, int turns);

  StatusType type() const { return StatusType::kAttackBoost; }
  void OnApply(Robot& robot);
  void OnTurnEnd(Robot& robot);
  bool TryMerge(Status& other);
  bool IsExpired() const { return remaining_turns_ <= 0; }
  std::unique_ptr<Status> Clone() const;
};

#endif
