#ifndef SQUARE_STRIKE_ABILITY_H_
#define SQUARE_STRIKE_ABILITY_H_

#include "ability.h"

class SquareStrikeAbility : public Ability {
 private:
  int energy_cost_;
  int damage_;
  int radius_;
  int radius_upgrade_;
  int level_;

 public:
  SquareStrikeAbility(int energy_cost, int damage, int radius,
                      int radius_upgrade);
  AbilityType type() const { return AbilityType::kSquareStrike; }
  int level() const { return level_; }
  int energy_cost() const { return energy_cost_; }
  int range() const { return radius_; }
  bool NeedsTarget() const { return false; }
  bool Execute(Robot& caster, Field& field, UnitManager& units, int target_x,
               int target_y);
  void Upgrade();
};

#endif