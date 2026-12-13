#ifndef ITEM_PRESENCE_STATUS_H_
#define ITEM_PRESENCE_STATUS_H_

#include <memory>

#include "base_status.h"
#include "item.h"

class ItemPresenceStatus : public BaseStatus {
 private:
  std::unique_ptr<Item> item_;

 public:
  explicit ItemPresenceStatus(std::unique_ptr<Item> item);

  StatusType type() const { return StatusType::kItemPresence; }
  void OnApply(Robot& robot);
  bool TryMerge(Status& other);
  bool IsExpired() const { return true; }
  std::unique_ptr<Status> Clone() const;
};

#endif  // ITEM_PRESENCE_STATUS_H_
