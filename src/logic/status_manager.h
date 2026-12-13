#ifndef STATUS_MANAGER_H_
#define STATUS_MANAGER_H_

#include <memory>
#include <vector>

#include "status.h"

class Robot;

class StatusManager {
 private:
  std::vector<std::unique_ptr<Status>> statuses_;
  void RemoveExpired();

 public:
  void AddStatus(std::unique_ptr<Status> status, Robot& robot);
  void ProcessTurnStart(Robot& robot);
  void ProcessTurnEnd(Robot& robot);
  int ProcessIncomingDamage(int damage);
  bool CanMove() const;
  bool CanUseAbility() const;
  void NotifyAbilityAttempt();
  void Clear();
  const std::vector<std::unique_ptr<Status>>& statuses() const {
    return statuses_;
  }
};

#endif
