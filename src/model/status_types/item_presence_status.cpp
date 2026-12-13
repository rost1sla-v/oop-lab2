#include "item_presence_status.h"

#include "inventory.h"
#include "robot.h"

ItemPresenceStatus::ItemPresenceStatus(std::unique_ptr<Item> item)
    : item_(std::move(item)) {}

void ItemPresenceStatus::OnApply(Robot& robot) {
  if (item_ && robot.inventory() != nullptr) {
    robot.inventory()->AddItem(item_->Clone());
  }
}

bool ItemPresenceStatus::TryMerge(Status& other) { return false; }

std::unique_ptr<Status> ItemPresenceStatus::Clone() const {
  return std::make_unique<ItemPresenceStatus>(item_ ? item_->Clone() : nullptr);
}
