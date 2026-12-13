#include "level_generator.h"

#include <cstdlib>

#include "attack_booster.h"
#include "burn_status.h"
#include "constants.h"
#include "energy_drink.h"
#include "heal_ability.h"
#include "healing_potion.h"
#include "item_presence_status.h"
#include "overload_status.h"
#include "shield_status.h"
#include "slowdown_status.h"
#include "teleport_ability.h"

void LevelGenerator::Generate(Field& field, UnitManager& units) const {
  units.ClearBots();
  units.player().SetPosition(config::kStartPlayerX, config::kStartPlayerY);
  SetupObstacles(field, config::kStartPlayerX, config::kStartPlayerY);
  SetupCellStatuses(field, config::kStartPlayerX, config::kStartPlayerY);
  SpawnEnemyBots(field, units, config::kInitialEnemiesCount);
  SpawnAllyBots(field, units, config::kInitialAlliesCount);
}

void LevelGenerator::SetupObstacles(Field& field, int player_x,
                                    int player_y) const {
  int total_cells = field.width() * field.height();
  int walls_count = static_cast<int>(total_cells * config::kObstacleSizeFactor);
  for (int i = 0; i < walls_count; ++i) {
    int x = std::rand() % field.width();
    int y = std::rand() % field.height();
    if (x == player_x && y == player_y) {
      continue;
    }
    field.GetCellModifiable(x, y).set_accessible(false);
  }
}

std::unique_ptr<Item> LevelGenerator::CreateRandomItem() const {
  switch (std::rand() % 3) {
    case 0:
      return std::make_unique<HealingPotion>(config::kHealingPotionAmount);
    case 1:
      return std::make_unique<EnergyDrink>(config::kEnergyDrinkAmount);
    default:
      return std::make_unique<AttackBooster>(config::kAttackBoostAmount,
                                             config::kAttackBoostTurns);
  }
}

std::unique_ptr<Status> LevelGenerator::CreateRandomCellStatus() const {
  switch (std::rand() % 5) {
    case 0:
      return std::make_unique<SlowdownStatus>(config::kSlowdownInitialTurns);
    case 1:
      return std::make_unique<OverloadStatus>();
    case 2:
      return std::make_unique<BurnStatus>(config::kBurnDefaultTurns,
                                          config::kBurnDamagePerTurn);
    case 3:
      return std::make_unique<ShieldStatus>(config::kDefaultShieldCapacity);
    default:
      return std::make_unique<ItemPresenceStatus>(CreateRandomItem());
  }
}

void LevelGenerator::AddStatusesToCell(Cell& cell) const {
  int roll = std::rand() % 100;
  int status_count = 0;
  if (roll < config::kTwoStatusesCellChance) {
    status_count = 2;
  } else if (roll <
             config::kTwoStatusesCellChance + config::kOneStatusCellChance) {
    status_count = 1;
  }

  for (int i = 0; i < status_count; ++i) {
    cell.AddStatus(CreateRandomCellStatus());
  }
}

void LevelGenerator::SetupCellStatuses(Field& field, int player_x,
                                       int player_y) const {
  for (int y = 0; y < field.height(); ++y) {
    for (int x = 0; x < field.width(); ++x) {
      if (x == player_x && y == player_y) {
        continue;
      }
      Cell& cell = field.GetCellModifiable(x, y);
      if (cell.is_accessible()) {
        AddStatusesToCell(cell);
      }
    }
  }
}

void LevelGenerator::AssignBotAbility(Robot& bot) const {
  if (std::rand() % 2 == 0) {
    bot.ability_manager().AddAbility(std::make_unique<HealAbility>(
        config::kHealEnergyCost, config::kHealInitialAmount,
        config::kHealAmountUpgrade));
    return;
  }
  bot.ability_manager().AddAbility(std::make_unique<TeleportAbility>(
      config::kTeleportInitialEnergyCost, config::kTeleportEnergyCostReduction,
      config::kTeleportMinEnergyCost, config::kTeleportRange));
}

void LevelGenerator::SpawnBots(Field& field, UnitManager& units, int count,
                               bool is_enemy) const {
  int spawned = 0;
  while (spawned < count) {
    int x = std::rand() % field.width();
    int y = std::rand() % field.height();

    if (!field.IsAccessible(x, y) || units.GetRobot(x, y) != nullptr) {
      continue;
    }

    Robot bot(config::kInitialBotHealth, config::kInitialBotAttackDamage,
              config::kInitialBotEnergy, is_enemy);
    bot.SetPosition(x, y);
    if (is_enemy) {
      AssignBotAbility(bot);
    }
    units.AddBot(std::move(bot));
    spawned++;
  }
}

void LevelGenerator::SpawnEnemyBots(Field& field, UnitManager& units,
                                    int bot_count) const {
  SpawnBots(field, units, bot_count, true);
}

void LevelGenerator::SpawnAllyBots(Field& field, UnitManager& units,
                                   int bot_count) const {
  SpawnBots(field, units, bot_count, false);
}
