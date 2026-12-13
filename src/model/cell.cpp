#include "cell.h"

#include <cstdlib>

#include "robot.h"

Cell::Cell() { is_accessible_ = true; }

void Cell::set_accessible(bool accessible) { is_accessible_ = accessible; }

void Cell::AddStatus(std::unique_ptr<Status> status) {
  if (status) {
    statuses_.push_back(std::move(status));
  }
}

void Cell::ApplyStatuses(Robot& robot) {
  if (statuses_.empty()) {
    return;
  }
  for (const auto& status : statuses_) {
    robot.AddStatus(status->Clone());
  }
  int remove_index = std::rand() % static_cast<int>(statuses_.size());
  statuses_.erase(statuses_.begin() + remove_index);
}
