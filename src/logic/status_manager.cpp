#include "status_manager.h"

void StatusManager::RemoveExpired() {
  std::vector<std::unique_ptr<Status>> active_statuses;
  for (auto& status : statuses_) {
    if (!status->IsExpired()) {
      active_statuses.push_back(std::move(status));
    }
  }
  statuses_ = std::move(active_statuses);
}

void StatusManager::AddStatus(std::unique_ptr<Status> status, Robot& robot) {
  if (!status) {
    return;
  }
  for (auto& existing : statuses_) {
    if (existing->TryMerge(*status)) {
      return;
    }
  }
  status->OnApply(robot);
  if (!status->IsExpired()) {
    statuses_.push_back(std::move(status));
  }
}

void StatusManager::ProcessTurnStart(Robot& robot) {
  for (auto& status : statuses_) {
    status->OnTurnStart(robot);
  }
  RemoveExpired();
}

void StatusManager::ProcessTurnEnd(Robot& robot) {
  for (auto& status : statuses_) {
    status->OnTurnEnd(robot);
  }
  RemoveExpired();
}

int StatusManager::ProcessIncomingDamage(int damage) {
  int current_damage = damage;
  for (auto& status : statuses_) {
    current_damage = status->ModifyIncomingDamage(current_damage);
  }
  RemoveExpired();
  return current_damage;
}

bool StatusManager::CanMove() const {
  for (const auto& status : statuses_) {
    if (!status->CanMove()) {
      return false;
    }
  }
  return true;
}

bool StatusManager::CanUseAbility() const {
  for (const auto& status : statuses_) {
    if (!status->CanUseAbility()) {
      return false;
    }
  }
  return true;
}

void StatusManager::NotifyAbilityAttempt() {
  for (auto& status : statuses_) {
    status->OnAbilityAttempt();
  }
  RemoveExpired();
}

void StatusManager::Clear() { statuses_.clear(); }
