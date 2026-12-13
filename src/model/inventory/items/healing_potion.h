#ifndef HEALING_POTION_H_
#define HEALING_POTION_H_

#include "item.h"

class HealingPotion : public Item {
 private:
  int heal_amount_;

 public:
  explicit HealingPotion(int heal_amount);

  ItemType type() const { return ItemType::kHealingPotion; }
  void Use(Robot& robot);
  std::unique_ptr<Item> Clone() const;
};

#endif
