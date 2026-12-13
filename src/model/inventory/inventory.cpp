#include "inventory.h"

void Inventory::AddItem(std::unique_ptr<Item> item) {
  if (item) {
    items_.push_back(std::move(item));
  }
}

bool Inventory::UseItem(int index, Robot& robot) {
  if (index < 0 || index >= items_.size()) {
    return false;
  }
  items_[index]->Use(robot);
  items_.erase(items_.begin() + index);
  return true;
}
