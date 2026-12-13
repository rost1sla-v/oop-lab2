#include "heal_ability.h"

#include <memory>

#include "robot.h"
#include "shield_status.h"

HealAbility::HealAbility(int energy_cost, int heal_amount, int heal_upgrade) {
  energy_cost_ = (energy_cost > 0) ? energy_cost : 1;
  heal_amount_ = (heal_amount > 0) ? heal_amount : 1;
  heal_upgrade_ = (heal_upgrade > 0) ? heal_upgrade : 1;
  level_ = 1;
}

bool HealAbility::Execute(Robot& caster, Field& field, UnitManager& units,
                          int target_x, int target_y) {
  int missing_health = caster.max_health() - caster.current_health();
  caster.Heal(heal_amount_);
  if (heal_amount_ > missing_health) {
    int shield_amount = heal_amount_ - missing_health;
    caster.AddStatus(std::make_unique<ShieldStatus>(shield_amount));
  }
  return true;
}

void HealAbility::Upgrade() {
  heal_amount_ += heal_upgrade_;
  ++level_;
}
