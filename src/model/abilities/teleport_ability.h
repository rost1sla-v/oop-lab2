#ifndef TELEPORT_ABILITY_H_
#define TELEPORT_ABILITY_H_

#include "ability.h"

class TeleportAbility : public Ability {
 private:
  int energy_cost_;
  int range_;
  int min_energy_cost_;
  int cost_reduction_;
  int level_;

 public:
  TeleportAbility(int energy_cost, int cost_reduction, int min_energy_cost,
                  int range);
  AbilityType type() const { return AbilityType::kTeleport; }
  int energy_cost() const { return energy_cost_; }
  int range() const { return range_; }
  int level() const { return level_; }
  bool NeedsTarget() const { return true; }
  bool Execute(Robot& caster, Field& field, UnitManager& units, int target_x,
               int target_y);
  void Upgrade();
};

#endif
