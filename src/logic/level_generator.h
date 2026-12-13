#ifndef LEVEL_GENERATOR_H_
#define LEVEL_GENERATOR_H_

#include <memory>

#include "field.h"
#include "item.h"
#include "status.h"
#include "unit_manager.h"

class LevelGenerator {
 private:
  void SetupObstacles(Field& field, int player_x, int player_y) const;
  void SetupCellStatuses(Field& field, int player_x, int player_y) const;
  void AddStatusesToCell(Cell& cell) const;
  std::unique_ptr<Status> CreateRandomCellStatus() const;
  std::unique_ptr<Item> CreateRandomItem() const;
  void AssignBotAbility(Robot& bot) const;
  void SpawnBots(Field& field, UnitManager& units, int count,
                 bool is_enemy) const;
  void SpawnEnemyBots(Field& field, UnitManager& units, int count) const;
  void SpawnAllyBots(Field& field, UnitManager& units, int count) const;

 public:
  void Generate(Field& field, UnitManager& units) const;
};

#endif
