#include "healing_potion.h"

#include "robot.h"

HealingPotion::HealingPotion(int heal_amount) {
  heal_amount_ = (heal_amount > 0) ? heal_amount : 1;
}

void HealingPotion::Use(Robot& robot) { robot.Heal(heal_amount_); }

std::unique_ptr<Item> HealingPotion::Clone() const {
  return std::make_unique<HealingPotion>(heal_amount_);
}
