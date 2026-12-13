#ifndef DISTANT_STRIKE_ABILITY_H_
#define DISTANT_STRIKE_ABILITY_H_

#include "ability.h"

class DistantStrikeAbility : public Ability {
 private:
  int energy_cost_;
  int damage_;
  int damage_upgrade_;
  int range_;
  int burn_turns_;
  int burn_damage_;
  int level_;

 public:
  DistantStrikeAbility(int energy_cost, int damage, int damage_upgrade,
                       int range, int burn_turns, int burn_damage);
  AbilityType type() const { return AbilityType::kDistantStrike; }
  int level() const { return level_; }
  int energy_cost() const { return energy_cost_; }
  int range() const { return range_; }
  bool NeedsTarget() const { return true; }
  bool Execute(Robot& caster, Field& field, UnitManager& units, int target_x,
               int target_y);
  void Upgrade();
};

#endif
