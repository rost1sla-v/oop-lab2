#ifndef BOT_CONTROLLER_H_
#define BOT_CONTROLLER_H_

#include "field.h"
#include "turn_controller.h"
#include "unit_manager.h"

class BotController {
 private:
  void TryUseBotAbility(Field& field, UnitManager& units, Robot& bot) const;
  void ProcessSingleBot(Field& field, UnitManager& units, TurnController& turn,
                        Robot& bot) const;

 public:
  void ProcessBotTurns(Field& field, UnitManager& units,
                       TurnController& turn) const;
};

#endif
