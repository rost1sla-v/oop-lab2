#include "field.h"

#include <algorithm>
#include <cmath>

#include "constants.h"

Field::Field(int height, int width) {
  if (height < config::kMinAllowedFieldHeight ||
      height > config::kMaxAllowedFieldHeight ||
      width < config::kMinAllowedFieldWidth ||
      width > config::kMaxAllowedFieldWidth) {
    height_ = config::kDefaultFieldHeight;
    width_ = config::kDefaultFieldWidth;
  } else {
    height_ = height;
    width_ = width;
  }
  grid_.resize(height_);
  for (int y = 0; y < height_; ++y) {
    grid_[y].resize(width_);
  }
}

bool Field::CheckCoordinates(int x, int y) const {
  return x >= 0 && x < width_ && y >= 0 && y < height_;
}

Cell& Field::GetCellModifiable(int x, int y) {
  if (!CheckCoordinates(x, y)) {
    return grid_[0][0];
  }
  return grid_[y][x];
}

bool Field::IsAccessible(int x, int y) const {
  if (!CheckCoordinates(x, y)) {
    return false;
  }
  return grid_[y][x].is_accessible();
}

int Field::GetDistance(int x1, int y1, int x2, int y2) const {
  return std::max(std::abs(x1 - x2), std::abs(y1 - y2));
}
