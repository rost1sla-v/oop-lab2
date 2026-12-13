#ifndef HEAL_ABILITY_H_
#define HEAL_ABILITY_H_

#include "ability.h"

class HealAbility : public Ability {
 private:
  int energy_cost_;
  int heal_amount_;
  int heal_upgrade_;
  int level_;

 public:
  HealAbility(int energy_cost, int heal_amount, int heal_upgrade);
  AbilityType type() const { return AbilityType::kHeal; }
  int energy_cost() const { return energy_cost_; }
  int range() const { return 0; }
  int level() const { return level_; }
  bool NeedsTarget() const { return false; }
  bool Execute(Robot& caster, Field& field, UnitManager& units, int target_x,
               int target_y);
  void Upgrade();
};

#endif
