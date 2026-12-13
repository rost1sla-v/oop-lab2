#include "turn_controller.h"

#include "constants.h"

void TurnController::HandleCollision(UnitManager& units, Robot& initiator,
                                     int target_x, int target_y) const {
  Robot* target = units.GetRobot(target_x, target_y);
  if (target == nullptr) {
    return;
  }
  initiator.Interact(*target);
  if (target->is_dead() && &initiator == &units.player()) {
    units.player().GainExperience(config::kInteractExperienceAmount);
  }
}

void TurnController::TryStepRobot(Field& field, UnitManager& units,
                                  Robot& robot, int target_x,
                                  int target_y) const {
  if (!field.IsAccessible(target_x, target_y)) {
    return;
  }
  if (units.GetRobot(target_x, target_y) != nullptr) {
    HandleCollision(units, robot, target_x, target_y);
  } else {
    robot.SetPosition(target_x, target_y);
    field.GetCellModifiable(target_x, target_y).ApplyStatuses(robot);
  }
}

void TurnController::MovePlayer(Field& field, UnitManager& units, int delta_x,
                                int delta_y) const {
  if (delta_x == 0 && delta_y == 0) {
    return;
  }
  PlayerRobot& player = units.player();
  if (player.status_manager().CanMove()) {
    TryStepRobot(field, units, player, player.x() + delta_x,
                 player.y() + delta_y);
  }
}

bool TurnController::SelectTarget(Field& field, UnitManager& units,
                                  Ability& ability, int& tx, int& ty) const {
  PlayerRobot& player = units.player();
  switch (ability.type()) {
    case AbilityType::kDistantStrike: {
      std::vector<Robot*> targets;
      for (Robot& bot : units.bots()) {
        if (!bot.is_dead() && field.GetDistance(player.x(), player.y(), bot.x(),
                                                bot.y()) <= ability.range()) {
          targets.push_back(&bot);
        }
      }
      if (targets.empty() || !callbacks_.on_select_distant_target) {
        return false;
      }
      return callbacks_.on_select_distant_target(targets, tx, ty);
    }
    case AbilityType::kTeleport:
      return callbacks_.on_select_teleport_target &&
             callbacks_.on_select_teleport_target(ability.range(), tx, ty);
    default:
      return false;
  }
}

void TurnController::AwardKills(UnitManager& units) const {
  int killed = 0;
  for (const Robot& bot : units.bots()) {
    if (bot.is_dead()) {
      ++killed;
    }
  }
  units.CleanDeadRobots();
  for (int i = 0; i < killed; ++i) {
    units.player().GainExperience(config::kInteractExperienceAmount);
  }
}

void TurnController::UsePlayerAbility(Field& field, UnitManager& units) const {
  if (!callbacks_.on_use_ability_menu) {
    return;
  }
  PlayerRobot& player = units.player();
  AbilityManager& manager = player.ability_manager();
  int choice = callbacks_.on_use_ability_menu();
  if (choice < 1 || choice > manager.size()) {
    return;
  }

  int index = choice - 1;
  Ability& ability = *manager.abilities()[index];
  int tx = player.x();
  int ty = player.y();

  if (ability.NeedsTarget() && !SelectTarget(field, units, ability, tx, ty)) {
    return;
  }
  if (manager.UseAbility(index, player, field, units, tx, ty)) {
    if (ability.type() == AbilityType::kTeleport) {
      field.GetCellModifiable(player.x(), player.y()).ApplyStatuses(player);
    }
    AwardKills(units);
  }
}

void TurnController::UsePlayerItem(UnitManager& units) const {
  if (!callbacks_.on_use_item_menu) {
    return;
  }
  PlayerRobot& player = units.player();
  Inventory* inv = player.inventory();
  if (inv == nullptr || inv->empty()) {
    return;
  }
  int choice = callbacks_.on_use_item_menu();
  if (choice >= 1 && choice <= inv->size()) {
    inv->UseItem(choice - 1, player);
  }
}
