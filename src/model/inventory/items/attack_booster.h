#ifndef ATTACK_BOOSTER_H_
#define ATTACK_BOOSTER_H_

#include "item.h"

class AttackBooster : public Item {
 private:
  int bonus_damage_;
  int duration_turns_;

 public:
  AttackBooster(int bonus_damage, int duration_turns);

  ItemType type() const { return ItemType::kAttackBooster; }
  void Use(Robot& robot);
  std::unique_ptr<Item> Clone() const;
};

#endif
