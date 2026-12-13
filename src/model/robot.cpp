#include "robot.h"

#include "constants.h"

Robot::Robot(int max_health, int attack_damage, int max_energy, bool is_enemy) {
  current_health_ = max_health;
  max_health_ = max_health;
  attack_damage_ = attack_damage;
  current_energy_ = max_energy;
  max_energy_ = max_energy;
  rank_ = config::kInitialRank;
  is_enemy_ = is_enemy;
  x_ = 0;
  y_ = 0;
}

void Robot::Heal(int health_amount) {
  if (health_amount < 0) {
    return;
  }
  current_health_ += health_amount;
  if (current_health_ > max_health_) {
    current_health_ = max_health_;
  }
}

void Robot::TakeDamage(int damage_amount) {
  if (damage_amount < 0) {
    return;
  }
  int actual_damage = status_manager_.ProcessIncomingDamage(damage_amount);
  current_health_ -= actual_damage;
  if (current_health_ < 0) {
    current_health_ = 0;
  }
}

void Robot::RestoreEnergy(int energy_amount) {
  if (energy_amount < 0) {
    return;
  }
  current_energy_ += energy_amount;
  if (current_energy_ > max_energy_) {
    current_energy_ = max_energy_;
  }
}

void Robot::ConsumeEnergy(int energy_amount) {
  if (energy_amount < 0) {
    return;
  }
  current_energy_ -= energy_amount;
  if (current_energy_ < 0) {
    current_energy_ = 0;
  }
}

void Robot::ModifyAttackDamage(int delta) {
  attack_damage_ += delta;
  if (attack_damage_ < 1) {
    attack_damage_ = 1;
  }
}

void Robot::SetPosition(int x, int y) {
  x_ = x;
  y_ = y;
}

void Robot::Interact(Robot& other) {
  if (is_enemy_ != other.is_enemy()) {
    other.TakeDamage(attack_damage_);
  } else {
    other.Heal(static_cast<int>(other.max_health_ * config::kHealCoefficient));
  }
}

void Robot::AddStatus(std::unique_ptr<Status> status) {
  status_manager_.AddStatus(std::move(status), *this);
}

bool Robot::CanUseAbility() const { return status_manager_.CanUseAbility(); }

void Robot::NotifyAbilityAttempt() { status_manager_.NotifyAbilityAttempt(); }
