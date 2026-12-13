#ifndef PLAYER_ROBOT_H_
#define PLAYER_ROBOT_H_

#include <functional>

#include "inventory.h"
#include "robot.h"

class PlayerRobot : public Robot {
 private:
  int current_experience_;
  int experience_for_next_rank_;
  Inventory inventory_;
  std::function<void(PlayerRobot&)> on_rank_up_;

  void CheckRankUp();

 public:
  PlayerRobot(int max_health, int attack_damage, int max_energy);

  void GainExperience(int experience_amount);
  void set_on_rank_up(std::function<void(PlayerRobot&)> callback) {
    on_rank_up_ = callback;
  }

  Inventory* inventory() { return &inventory_; }
  const Inventory* inventory() const { return &inventory_; }
};

#endif
