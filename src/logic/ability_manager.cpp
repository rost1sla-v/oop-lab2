#include "ability_manager.h"

#include "robot.h"

bool AbilityManager::HasAbility(AbilityType type) const {
  for (const auto& ability : abilities_) {
    if (ability->type() == type) {
      return true;
    }
  }
  return false;
}

bool AbilityManager::AddAbility(std::unique_ptr<Ability> ability) {
  if (!ability || HasAbility(ability->type())) {
    return false;
  }
  abilities_.push_back(std::move(ability));
  return true;
}

bool AbilityManager::UpgradeAbility(int index) {
  if (index < 0 || index >= size()) {
    return false;
  }
  abilities_[index]->Upgrade();
  return true;
}

bool AbilityManager::UseAbility(int index, Robot& caster, Field& field,
                                UnitManager& units, int target_x,
                                int target_y) {
  if (index < 0 || index >= size()) {
    return false;
  }
  if (!caster.CanUseAbility()) {
    caster.NotifyAbilityAttempt();
    return false;
  }
  Ability& ability = *abilities_[index];
  if (caster.current_energy() < ability.energy_cost()) {
    return false;
  }
  if (!ability.Execute(caster, field, units, target_x, target_y)) {
    return false;
  }
  caster.ConsumeEnergy(ability.energy_cost());
  return true;
}
