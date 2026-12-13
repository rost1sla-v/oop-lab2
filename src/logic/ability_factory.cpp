#include "ability_factory.h"

#include "constants.h"
#include "distant_strike_ability.h"
#include "heal_ability.h"
#include "square_strike_ability.h"
#include "teleport_ability.h"

std::unique_ptr<Ability> AbilityFactory::Create(AbilityType type) const {
  switch (type) {
    case AbilityType::kSquareStrike:
      return std::make_unique<SquareStrikeAbility>(
          config::kSquareStrikeEnergyCost, config::kSquareStrikeDamage,
          config::kSquareStrikeInitialRadius,
          config::kSquareStrikeRadiusUpgrade);
    case AbilityType::kDistantStrike:
      return std::make_unique<DistantStrikeAbility>(
          config::kDistantStrikeEnergyCost, config::kDistantStrikeInitialDamage,
          config::kDistantStrikeDamageUpgrade, config::kDistantStrikeRange,
          config::kBurnDefaultTurns, config::kBurnDamagePerTurn);
    case AbilityType::kHeal:
      return std::make_unique<HealAbility>(config::kHealEnergyCost,
                                           config::kHealInitialAmount,
                                           config::kHealAmountUpgrade);
    default:
      return std::make_unique<TeleportAbility>(
          config::kTeleportInitialEnergyCost,
          config::kTeleportEnergyCostReduction, config::kTeleportMinEnergyCost,
          config::kTeleportRange);
  }
}

void AbilityFactory::ApplyReward(PlayerRobot& player, int choice) const {
  if (choice < 1 || choice > 4) {
    return;
  }
  AbilityType chosen = static_cast<AbilityType>(choice - 1);
  AbilityManager& manager = player.ability_manager();

  for (int i = 0; i < manager.size(); ++i) {
    if (manager.abilities()[i]->type() == chosen) {
      manager.UpgradeAbility(i);
      return;
    }
  }
  manager.AddAbility(Create(chosen));
}
