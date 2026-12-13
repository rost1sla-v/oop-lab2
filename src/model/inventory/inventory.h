#ifndef INVENTORY_H_
#define INVENTORY_H_

#include <memory>
#include <vector>

#include "item.h"

class Robot;

class Inventory {
 private:
  std::vector<std::unique_ptr<Item>> items_;

 public:
  void AddItem(std::unique_ptr<Item> item);
  bool UseItem(int index, Robot& robot);
  int size() const { return items_.size(); }
  bool empty() const { return items_.empty(); }
  const std::vector<std::unique_ptr<Item>>& items() const { return items_; }
};

#endif
