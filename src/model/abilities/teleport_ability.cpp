#include "teleport_ability.h"

#include "field.h"
#include "robot.h"
#include "unit_manager.h"

TeleportAbility::TeleportAbility(int energy_cost, int cost_reduction,
                                 int min_energy_cost, int range) {
  energy_cost_ = (energy_cost > 0) ? energy_cost : 1;
  cost_reduction_ = (cost_reduction > 0) ? cost_reduction : 1;
  min_energy_cost_ = (min_energy_cost > 0) ? min_energy_cost : 1;
  range_ = (range > 0) ? range : 1;
  level_ = 1;
}

bool TeleportAbility::Execute(Robot& caster, Field& field, UnitManager& units,
                              int target_x, int target_y) {
  if (target_x == caster.x() && target_y == caster.y()) {
    return false;
  }
  if (field.GetDistance(caster.x(), caster.y(), target_x, target_y) > range_) {
    return false;
  }
  if (!field.IsAccessible(target_x, target_y)) {
    return false;
  }
  if (units.GetRobot(target_x, target_y) != nullptr) {
    return false;
  }
  caster.SetPosition(target_x, target_y);
  return true;
}

void TeleportAbility::Upgrade() {
  energy_cost_ -= cost_reduction_;
  if (energy_cost_ <= min_energy_cost_) {
    energy_cost_ = min_energy_cost_;
  }
  ++level_;
}
