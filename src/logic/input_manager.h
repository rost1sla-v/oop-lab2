#ifndef INPUT_MANAGER_H_
#define INPUT_MANAGER_H_

#include <map>
#include <string>

#include "command.h"

class InputManager {
 private:
  std::map<char, Command> key_bindings_;
  bool IsNumber(const std::string& text) const;

 public:
  InputManager();
  Command GetCommand() const;
  int ReadChoice(int min_val, int max_val) const;
  char ReadActionKey() const;
};

#endif
