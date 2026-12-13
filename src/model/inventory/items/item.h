#ifndef ITEM_H_
#define ITEM_H_

#include <memory>

#include "item_type.h"

class Robot;

class Item {
 public:
  virtual ~Item() = default;

  virtual ItemType type() const = 0;
  virtual void Use(Robot& robot) = 0;
  virtual std::unique_ptr<Item> Clone() const = 0;
};

#endif
