#ifndef ABILITY_H_
#define ABILITY_H_

#include "ability_type.h"

class Robot;
class Field;
class UnitManager;

class Ability {
 public:
  virtual ~Ability() = default;
  virtual AbilityType type() const = 0;
  virtual int energy_cost() const = 0;
  virtual int range() const = 0;
  virtual int level() const = 0;
  virtual bool NeedsTarget() const = 0;
  virtual bool Execute(Robot& caster, Field& field, UnitManager& units,
                       int target_x, int target_y) = 0;
  virtual void Upgrade() = 0;
};

#endif
