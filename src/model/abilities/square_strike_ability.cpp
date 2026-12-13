#include "square_strike_ability.h"

#include <memory>

#include "field.h"
#include "overload_status.h"
#include "robot.h"
#include "unit_manager.h"

SquareStrikeAbility::SquareStrikeAbility(int energy_cost, int damage,
                                         int radius, int radius_upgrade) {
  energy_cost_ = (energy_cost > 0) ? energy_cost : 1;
  damage_ = (damage > 0) ? damage : 1;
  radius_ = (radius > 0) ? radius : 1;
  radius_upgrade_ = (radius_upgrade > 0) ? radius_upgrade : 1;
  level_ = 1;
}

bool SquareStrikeAbility::Execute(Robot& caster, Field& field,
                                  UnitManager& units, int target_x,
                                  int target_y) {
  for (int y = caster.y() - radius_; y <= caster.y() + radius_; ++y) {
    for (int x = caster.x() - radius_; x <= caster.x() + radius_; ++x) {
      if (x == caster.x() && y == caster.y()) {
        continue;
      }
      if (field.GetDistance(caster.x(), caster.y(), x, y) > radius_) {
        continue;
      }
      if (!field.IsAccessible(x, y)) {
        continue;
      }

      Robot* target = units.GetRobot(x, y);
      if (target != nullptr) {
        target->TakeDamage(damage_);
        target->AddStatus(std::make_unique<OverloadStatus>());
      }
    }
  }
  return true;
}

void SquareStrikeAbility::Upgrade() {
  radius_ += radius_upgrade_;
  ++level_;
}
