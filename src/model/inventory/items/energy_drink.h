#ifndef ENERGY_DRINK_H_
#define ENERGY_DRINK_H_

#include "item.h"

class EnergyDrink : public Item {
 private:
  int energy_amount_;

 public:
  explicit EnergyDrink(int energy_amount);

  ItemType type() const { return ItemType::kEnergyDrink; }
  void Use(Robot& robot);
  std::unique_ptr<Item> Clone() const;
};

#endif