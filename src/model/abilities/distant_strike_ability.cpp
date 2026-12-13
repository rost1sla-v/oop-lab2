#include "distant_strike_ability.h"

#include <memory>

#include "burn_status.h"
#include "field.h"
#include "robot.h"
#include "unit_manager.h"

DistantStrikeAbility::DistantStrikeAbility(int energy_cost, int damage,
                                           int damage_upgrade, int range,
                                           int burn_turns, int burn_damage) {
  energy_cost_ = (energy_cost > 0) ? energy_cost : 1;
  damage_ = (damage > 0) ? damage : 1;
  damage_upgrade_ = (damage_upgrade > 0) ? damage_upgrade : 1;
  range_ = (range > 0) ? range : 1;
  burn_turns_ = (burn_turns > 0) ? burn_turns : 1;
  burn_damage_ = (burn_damage > 0) ? burn_damage : 1;
  level_ = 1;
}

bool DistantStrikeAbility::Execute(Robot& caster, Field& field,
                                   UnitManager& units, int target_x,
                                   int target_y) {
  if (target_x == caster.x() && target_y == caster.y()) {
    return false;
  }
  if (field.GetDistance(caster.x(), caster.y(), target_x, target_y) > range_) {
    return false;
  }

  Robot* target = units.GetRobot(target_x, target_y);
  if (target == nullptr) {
    return false;
  }

  target->TakeDamage(damage_);
  target->AddStatus(std::make_unique<BurnStatus>(burn_turns_, burn_damage_));
  return true;
}

void DistantStrikeAbility::Upgrade() {
  damage_ += damage_upgrade_;
  ++level_;
}
