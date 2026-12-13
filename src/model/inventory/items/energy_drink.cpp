#include "energy_drink.h"

#include "robot.h"

EnergyDrink::EnergyDrink(int energy_amount) {
  energy_amount_ = (energy_amount > 0) ? energy_amount : 1;
}

void EnergyDrink::Use(Robot& robot) { robot.RestoreEnergy(energy_amount_); }

std::unique_ptr<Item> EnergyDrink::Clone() const {
  return std::make_unique<EnergyDrink>(energy_amount_);
}
