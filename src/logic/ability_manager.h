#ifndef ABILITY_MANAGER_H_
#define ABILITY_MANAGER_H_

#include <memory>
#include <vector>

#include "ability.h"

class Robot;
class Field;
class UnitManager;

class AbilityManager {
 private:
  std::vector<std::unique_ptr<Ability>> abilities_;

 public:
  bool HasAbility(AbilityType type) const;
  bool AddAbility(std::unique_ptr<Ability> ability);
  bool UpgradeAbility(int index);
  bool UseAbility(int index, Robot& caster, Field& field, UnitManager& units,
                  int target_x, int target_y);
  int size() const { return abilities_.size(); }
  bool empty() const { return abilities_.empty(); }
  const std::vector<std::unique_ptr<Ability>>& abilities() const {
    return abilities_;
  }
};

#endif
