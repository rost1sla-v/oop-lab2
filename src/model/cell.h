#ifndef CELL_H_
#define CELL_H_

#include <memory>
#include <vector>

#include "status.h"

class Robot;

class Cell {
 private:
  bool is_accessible_;
  std::vector<std::unique_ptr<Status>> statuses_;

 public:
  Cell();
  void set_accessible(bool accessible);
  bool is_accessible() const { return is_accessible_; }
  void AddStatus(std::unique_ptr<Status> status);
  void ApplyStatuses(Robot& robot);
  bool has_statuses() const { return !statuses_.empty(); }
  const std::vector<std::unique_ptr<Status>>& statuses() const {
    return statuses_;
  }
};

#endif
