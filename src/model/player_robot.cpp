#include "player_robot.h"

#include "constants.h"

PlayerRobot::PlayerRobot(int max_health, int attack_damage, int max_energy)
    : Robot(max_health, attack_damage, max_energy, false) {
  current_experience_ = config::kInitialExperience;
  experience_for_next_rank_ = config::kInitialMaxRankExperience;
}

void PlayerRobot::CheckRankUp() {
  while (current_experience_ >= experience_for_next_rank_) {
    current_experience_ -= experience_for_next_rank_;
    max_health_ += config::kRobotMaxHealthUp;
    attack_damage_ += config::kAttackDamageUp;
    max_energy_ += config::kMaxEnergyUp;
    rank_++;
    current_energy_ = max_energy_;
    current_health_ = max_health_;
    experience_for_next_rank_ += config::kExperienceUp;
    if (on_rank_up_) {
      on_rank_up_(*this);
    }
  }
}

void PlayerRobot::GainExperience(int experience_amount) {
  if (experience_amount < 0) {
    return;
  }
  current_experience_ += experience_amount;
  CheckRankUp();
}
