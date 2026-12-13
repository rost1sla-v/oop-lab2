#include "unit_manager.h"

#include <utility>

#include "constants.h"

UnitManager::UnitManager()
    : player_(config::kPlayerInitialHealth, config::kPlayerInitialAttackDamage,
              config::kPlayerInitialEnergy) {}

void UnitManager::ClearBots() { bots_.clear(); }

void UnitManager::AddBot(Robot&& bot) { bots_.push_back(std::move(bot)); }

Robot* UnitManager::GetRobot(int x, int y) {
  if (player_.current_health() > 0 && player_.x() == x && player_.y() == y) {
    return &player_;
  }
  for (Robot& bot : bots_) {
    if (bot.current_health() > 0 && bot.x() == x && bot.y() == y) {
      return &bot;
    }
  }
  return nullptr;
}

void UnitManager::CleanDeadRobots() {
  std::vector<Robot> alive_bots;
  for (Robot& bot : bots_) {
    if (bot.current_health() > 0) {
      alive_bots.push_back(std::move(bot));
    }
  }
  bots_ = std::move(alive_bots);
}

void UnitManager::RestoreEnergyAll() {
  player_.RestoreEnergy(config::kSupplyingEnergyAmount);
  for (Robot& unit : bots_) {
    if (unit.current_health() > 0) {
      unit.RestoreEnergy(config::kSupplyingEnergyAmount);
    }
  }
}

bool UnitManager::CheckVictoryCondition() const {
  for (const Robot& bot : bots_) {
    if (bot.is_enemy() && bot.current_health() > 0) {
      return false;
    }
  }
  return true;
}
