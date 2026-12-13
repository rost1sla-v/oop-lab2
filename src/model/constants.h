#ifndef CONSTANTS_H_
#define CONSTANTS_H_

namespace config {
// Robot
constexpr int kRobotMaxHealthUp = 150;
constexpr int kAttackDamageUp = 25;
constexpr int kMaxEnergyUp = 20;
constexpr int kExperienceUp = 50;
constexpr int kInitialMaxRankExperience = 100;
constexpr int kInitialExperience = 0;
constexpr int kInitialRank = 1;
constexpr double kHealCoefficient = 0.3;

// Field
constexpr int kMinAllowedFieldWidth = 5;
constexpr int kMinAllowedFieldHeight = 5;
constexpr int kMaxAllowedFieldHeight = 35;
constexpr int kMaxAllowedFieldWidth = 35;
constexpr int kDefaultFieldHeight = 10;
constexpr int kDefaultFieldWidth = 10;

// Game
constexpr int kPlayerInitialHealth = 100;
constexpr int kPlayerInitialAttackDamage = 25;
constexpr int kPlayerInitialEnergy = 50;
constexpr int kStartPlayerX = 0;
constexpr int kStartPlayerY = 0;
constexpr double kObstacleSizeFactor = 0.20;
constexpr int kInitialEnemiesCount = 3;
constexpr int kInitialAlliesCount = 2;
constexpr int kSupplyingEnergyAmount = 10;
constexpr int kInitialBotHealth = 60;
constexpr int kInitialBotAttackDamage = 15;
constexpr int kInitialBotEnergy = 30;
constexpr int kInteractExperienceAmount = 50;
constexpr int kDirectionsAmount = 4;

// Cell status chances (%)
constexpr int kTwoStatusesCellChance = 15;
constexpr int kOneStatusCellChance = 35;

// Statuses
constexpr int kSlowdownInitialTurns = 1;
constexpr int kBurnDefaultTurns = 3;
constexpr int kBurnDamagePerTurn = 10;
constexpr int kDefaultShieldCapacity = 25;
constexpr int kAttackBoostAmount = 15;
constexpr int kAttackBoostTurns = 3;

// Items
constexpr int kHealingPotionAmount = 40;
constexpr int kEnergyDrinkAmount = 30;

// Abilities
constexpr int kSquareStrikeEnergyCost = 20;
constexpr int kSquareStrikeDamage = 20;
constexpr int kSquareStrikeInitialRadius = 1;
constexpr int kSquareStrikeRadiusUpgrade = 1;
constexpr int kDistantStrikeEnergyCost = 15;
constexpr int kDistantStrikeInitialDamage = 25;
constexpr int kDistantStrikeDamageUpgrade = 15;
constexpr int kDistantStrikeRange = 3;
constexpr int kHealEnergyCost = 15;
constexpr int kHealInitialAmount = 30;
constexpr int kHealAmountUpgrade = 15;
constexpr int kTeleportInitialEnergyCost = 20;
constexpr int kTeleportEnergyCostReduction = 5;
constexpr int kTeleportMinEnergyCost = 5;
constexpr int kTeleportRange = 5;
}  // namespace config

#endif
