#ifndef FIELD_H
#define FIELD_H
#include <vector>

#include "cell.h"

class Field {
 private:
  int height_;
  int width_;
  std::vector<std::vector<Cell>> grid_;
  bool CheckCoordinates(int x, int y) const;

 public:
  bool IsAccessible(int x, int y) const;
  Field(int height, int width);
  Cell& GetCellModifiable(int x, int y);
  int GetDistance(int x1, int y1, int x2, int y2) const;
  int width() const { return width_; }
  int height() const { return height_; }
};
#endif