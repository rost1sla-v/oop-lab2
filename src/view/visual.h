#ifndef VISUAL_H_
#define VISUAL_H_

#include <string>

#include "game.h"
#include "render_mode.h"

class Visual {
 private:
  RenderMode mode_;
  int highlight_x_;
  int highlight_y_;
  int cursor_x_;
  int cursor_y_;
  int teleport_range_;

  std::string GetRobotText(Game& game, const Robot* robot, int x, int y) const;
  std::string GetFloorText(Game& game, int x, int y) const;
  std::string GetCellText(Game& game, int x, int y) const;
  std::string GetStatusColor(const Cell& cell) const;
  std::string GetStatusName(StatusType type) const;
  std::string GetModeName() const;
  void PrintStats(const PlayerRobot& player) const;

 public:
  Visual();
  void ToggleMode();
  void SetHighlight(int x, int y);
  void SetTeleportOverlay(int range, int cursor_x, int cursor_y);
  void ClearOverlays();
  void Render(Game& game) const;
  void ShowGameOver(bool is_victory) const;
};

#endif
