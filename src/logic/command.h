#ifndef COMMAND_H_
#define COMMAND_H_

enum class Command {
  kMoveUp,
  kMoveDown,
  kMoveLeft,
  kMoveRight,
  kWait,
  kUseAbility,
  kUseItem,
  kToggleRenderMode,
  kQuit,
  kInvalid
};

#endif  // COMMAND_H_
