#ifndef ROBOT_H_
#define ROBOT_H_

#include <memory>

#include "ability_manager.h"
#include "inventory.h"
#include "status_manager.h"

class Robot {
 protected:
  int current_health_;
  int max_health_;
  int attack_damage_;
  int current_energy_;
  int max_energy_;
  int rank_;
  bool is_enemy_;
  int x_;
  int y_;
  StatusManager status_manager_;
  AbilityManager ability_manager_;

 public:
  Robot(int max_health, int attack_damage, int max_energy, bool is_enemy);
  Robot(Robot&&) = default;
  Robot& operator=(Robot&&) = default;
  virtual ~Robot() = default;
  void Heal(int health_amount);
  void TakeDamage(int damage_amount);
  void RestoreEnergy(int energy_amount);
  void ConsumeEnergy(int energy_amount);
  void ModifyAttackDamage(int delta);
  void SetPosition(int x, int y);
  void Interact(Robot& other);
  void AddStatus(std::unique_ptr<Status> status);
  bool CanUseAbility() const;
  void NotifyAbilityAttempt();
  virtual Inventory* inventory() { return nullptr; }
  virtual const Inventory* inventory() const { return nullptr; }
  int x() const { return x_; }
  int y() const { return y_; }
  int current_health() const { return current_health_; }
  int max_health() const { return max_health_; }
  int attack_damage() const { return attack_damage_; }
  int current_energy() const { return current_energy_; }
  int max_energy() const { return max_energy_; }
  int rank() const { return rank_; }
  bool is_enemy() const { return is_enemy_; }
  bool is_dead() const { return current_health_ <= 0; }

  StatusManager& status_manager() { return status_manager_; }
  const StatusManager& status_manager() const { return status_manager_; }
  AbilityManager& ability_manager() { return ability_manager_; }
  const AbilityManager& ability_manager() const { return ability_manager_; }
};

#endif
