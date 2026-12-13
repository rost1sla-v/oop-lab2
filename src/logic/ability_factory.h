#ifndef ABILITY_FACTORY_H_
#define ABILITY_FACTORY_H_

#include <memory>

#include "ability.h"
#include "ability_type.h"
#include "player_robot.h"

class AbilityFactory {
 public:
  std::unique_ptr<Ability> Create(AbilityType type) const;
  void ApplyReward(PlayerRobot& player, int choice) const;
};

#endif