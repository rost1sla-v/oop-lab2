#include "visual.h"

#include <iostream>

Visual::Visual() {
  mode_ = RenderMode::kStandard;
  highlight_x_ = -1;
  highlight_y_ = -1;
  cursor_x_ = -1;
  cursor_y_ = -1;
  teleport_range_ = 0;
}

void Visual::ToggleMode() {
  switch (mode_) {
    case RenderMode::kStandard:
      mode_ = RenderMode::kEnemyHighlight;
      break;
    case RenderMode::kEnemyHighlight:
      mode_ = RenderMode::kObstaclesHighlight;
      break;
    case RenderMode::kObstaclesHighlight:
      mode_ = RenderMode::kStatusCell;
      break;
    default:
      mode_ = RenderMode::kStandard;
      break;
  }
}

void Visual::SetHighlight(int x, int y) {
  highlight_x_ = x;
  highlight_y_ = y;
}

void Visual::SetTeleportOverlay(int range, int cursor_x, int cursor_y) {
  teleport_range_ = range;
  cursor_x_ = cursor_x;
  cursor_y_ = cursor_y;
}

void Visual::ClearOverlays() {
  highlight_x_ = -1;
  highlight_y_ = -1;
  cursor_x_ = -1;
  cursor_y_ = -1;
  teleport_range_ = 0;
}

std::string Visual::GetStatusName(StatusType type) const {
  switch (type) {
    case StatusType::kSlowdown:
      return "Slowdown";
    case StatusType::kOverload:
      return "Overload";
    case StatusType::kBurn:
      return "Burn";
    case StatusType::kShield:
      return "Shield";
    case StatusType::kAttackBoost:
      return "Attack Boost";
    default:
      return "Item";
  }
}

std::string Visual::GetModeName() const {
  switch (mode_) {
    case RenderMode::kEnemyHighlight:
      return "Enemy Highlight";
    case RenderMode::kObstaclesHighlight:
      return "Obstacles Highlight";
    case RenderMode::kStatusCell:
      return "Status Cells";
    default:
      return "Standard";
  }
}

std::string Visual::GetStatusColor(const Cell& cell) const {
  const auto& statuses = cell.statuses();
  if (statuses.size() > 1) {
    return "\033[96m";
  }
  switch (statuses[0]->type()) {
    case StatusType::kBurn:
      return "\033[33m";
    case StatusType::kShield:
      return "\033[93m";
    case StatusType::kOverload:
      return "\033[35m";
    case StatusType::kSlowdown:
      return "\033[92m";
    default:
      return "\033[36m";
  }
}

std::string Visual::GetRobotText(Game& game, const Robot* robot, int x,
                                 int y) const {
  if (highlight_x_ == x && highlight_y_ == y) {
    return std::string("\033[93m") + (robot->is_enemy() ? "E" : "A") +
           "\033[0m";
  }
  if (robot == &game.robot_player()) {
    return "\033[97mP\033[0m";
  }
  if (!robot->is_enemy()) {
    return "\033[37mA\033[0m";
  }
  for (const auto& st : robot->status_manager().statuses()) {
    if (st->type() == StatusType::kBurn) {
      return "\033[33mE\033[0m";
    }
  }
  return (mode_ == RenderMode::kEnemyHighlight ? "\033[31mE\033[0m"
                                               : "\033[37mE\033[0m");
}

std::string Visual::GetFloorText(Game& game, int x, int y) const {
  const Field& field = game.field();
  const PlayerRobot& player = game.robot_player();
  if (teleport_range_ > 0 &&
      field.GetDistance(player.x(), player.y(), x, y) <= teleport_range_) {
    return "\033[38;5;244m.\033[0m";
  }
  const Cell& cell = const_cast<Field&>(field).GetCellModifiable(x, y);
  if (mode_ == RenderMode::kStatusCell && cell.has_statuses()) {
    return GetStatusColor(cell) + ".\033[0m";
  }
  return "\033[37m.\033[0m";
}

std::string Visual::GetCellText(Game& game, int x, int y) const {
  if (cursor_x_ == x && cursor_y_ == y) {
    return "\033[97mx\033[0m";
  }
  if (!game.field().IsAccessible(x, y)) {
    return (mode_ == RenderMode::kObstaclesHighlight ? "\033[90m#\033[0m"
                                                     : "\033[37m#\033[0m");
  }
  const Robot* robot = game.units().GetRobot(x, y);
  if (robot != nullptr) {
    return GetRobotText(game, robot, x, y);
  }
  return GetFloorText(game, x, y);
}

void Visual::PrintStats(const PlayerRobot& player) const {
  std::cout << "\n=== PLAYER STATS ===\n"
            << "HP: " << player.current_health() << "/" << player.max_health()
            << " | EN: " << player.current_energy() << "/"
            << player.max_energy() << " | ATK: " << player.attack_damage()
            << " | Rank: " << player.rank() << " | View: " << GetModeName()
            << "\nStatuses: ";

  const auto& statuses = player.status_manager().statuses();
  if (statuses.empty()) {
    std::cout << "None\n\n";
    return;
  }
  for (int i = 0; i < static_cast<int>(statuses.size()); ++i) {
    std::cout << GetStatusName(statuses[i]->type())
              << (i + 1 < static_cast<int>(statuses.size()) ? ", " : "");
  }
  std::cout << "\n\n";
}

void Visual::Render(Game& game) const {
  PrintStats(game.robot_player());
  const Field& field = game.field();
  for (int y = 0; y < field.height(); ++y) {
    for (int x = 0; x < field.width(); ++x) {
      std::cout << GetCellText(game, x, y) << ' ';
    }
    std::cout << "\n";
  }

  if (mode_ == RenderMode::kStatusCell) {
    std::cout << "Legend: \033[33mBurn\033[0m | \033[93mShield\033[0m | "
              << "\033[35mOverload\033[0m | \033[92mSlowdown\033[0m | "
              << "\033[36mItem\033[0m | \033[96m2 Statuses\033[0m\n";
  }
  std::cout << "\nControls: W/A/S/D (move), E (pass), F (ability), I "
               "(inventory), V (view), Q (quit)\nEnter move: ";
}

void Visual::ShowGameOver(bool is_victory) const {
  std::cout << "\n====================\n"
            << (is_victory ? "   VICTORY! All enemies destroyed.\n"
                           : "   GAME OVER! Your robot was destroyed.\n")
            << "====================\n";
}
