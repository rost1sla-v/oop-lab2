#ifndef STATUS_H_
#define STATUS_H_

#include <memory>

#include "status_type.h"

class Robot;

class Status {
 public:
  virtual ~Status() = default;
  virtual StatusType type() const = 0;
  virtual void OnApply(Robot& robot) = 0;
  virtual void OnTurnStart(Robot& robot) = 0;
  virtual void OnTurnEnd(Robot& robot) = 0;
  virtual int ModifyIncomingDamage(int damage) = 0;
  virtual bool CanMove() const = 0;
  virtual bool CanUseAbility() const = 0;
  virtual void OnAbilityAttempt() = 0;
  virtual bool TryMerge(Status& other) = 0;
  virtual bool IsExpired() const = 0;
  virtual std::unique_ptr<Status> Clone() const = 0;
};

#endif
