#include "bot_controller.h"

#include <cstdlib>

#include "constants.h"

void BotController::TryUseBotAbility(Field& field, UnitManager& units,
                                     Robot& bot) const {
  AbilityManager& manager = bot.ability_manager();
  if (manager.empty()) {
    return;
  }
  Ability& ability = *manager.abilities()[0];
  switch (ability.type()) {
    case AbilityType::kHeal:
      if (bot.current_health() < bot.max_health()) {
        manager.UseAbility(0, bot, field, units, bot.x(), bot.y());
      }
      break;
    case AbilityType::kTeleport:
      if ((std::rand() % 100) < 30) {
        int r = ability.range();
        int tx = bot.x() + (std::rand() % (2 * r + 1)) - r;
        int ty = bot.y() + (std::rand() % (2 * r + 1)) - r;
        if (manager.UseAbility(0, bot, field, units, tx, ty)) {
          field.GetCellModifiable(bot.x(), bot.y()).ApplyStatuses(bot);
        }
      }
      break;
    default:
      break;
  }
}

void BotController::ProcessSingleBot(Field& field, UnitManager& units,
                                     TurnController& turn, Robot& bot) const {
  if (bot.is_dead()) {
    return;
  }
  bot.status_manager().ProcessTurnStart(bot);
  if (bot.is_dead()) {
    return;
  }
  if (bot.is_enemy()) {
    TryUseBotAbility(field, units, bot);
  }
  if (!bot.status_manager().CanMove()) {
    bot.status_manager().ProcessTurnEnd(bot);
    return;
  }

  const int dx[4] = {0, 0, -1, 1};
  const int dy[4] = {-1, 1, 0, 0};
  int dir = std::rand() % config::kDirectionsAmount;
  turn.TryStepRobot(field, units, bot, bot.x() + dx[dir], bot.y() + dy[dir]);
  bot.status_manager().ProcessTurnEnd(bot);
}

void BotController::ProcessBotTurns(Field& field, UnitManager& units,
                                    TurnController& turn) const {
  for (Robot& unit : units.bots()) {
    ProcessSingleBot(field, units, turn, unit);
  }
}
