#ifndef UNIT_MANAGER_H_
#define UNIT_MANAGER_H_

#include <vector>

#include "player_robot.h"
#include "robot.h"

class UnitManager {
 private:
  PlayerRobot player_;
  std::vector<Robot> bots_;

 public:
  UnitManager();
  void ClearBots();
  void AddBot(Robot&& bot);
  Robot* GetRobot(int x, int y);
  void RestoreEnergyAll();
  void CleanDeadRobots();
  bool CheckVictoryCondition() const;
  PlayerRobot& player() { return player_; }
  const PlayerRobot& player() const { return player_; }
  std::vector<Robot>& bots() { return bots_; }
};

#endif
