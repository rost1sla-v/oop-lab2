#include "input_manager.h"

#include <cctype>
#include <iostream>

InputManager::InputManager()
    : key_bindings_{
          {'w', Command::kMoveUp},   {'s', Command::kMoveDown},
          {'a', Command::kMoveLeft}, {'d', Command::kMoveRight},
          {'e', Command::kWait},     {'f', Command::kUseAbility},
          {'i', Command::kUseItem},  {'v', Command::kToggleRenderMode},
          {'q', Command::kQuit}} {}

bool InputManager::IsNumber(const std::string& text) const {
  if (text.empty()) {
    return false;
  }
  for (char ch : text) {
    if (!std::isdigit(static_cast<unsigned char>(ch))) {
      return false;
    }
  }
  return true;
}

Command InputManager::GetCommand() const {
  char input;
  if (!(std::cin >> input)) {
    return Command::kQuit;
  }
  char key = static_cast<char>(std::tolower(static_cast<unsigned char>(input)));
  auto it = key_bindings_.find(key);
  if (it != key_bindings_.end()) {
    return it->second;
  }
  return Command::kInvalid;
}

int InputManager::ReadChoice(int min_val, int max_val) const {
  std::string token;
  while (std::cin >> token) {
    if (token == "q" || token == "Q") {
      return -1;
    }
    if (!IsNumber(token)) {
      continue;
    }
    int val = std::stoi(token);
    if (val >= min_val && val <= max_val) {
      return val;
    }
  }
  return -1;
}

char InputManager::ReadActionKey() const {
  char input;
  if (!(std::cin >> input)) {
    return 'q';
  }
  return static_cast<char>(std::tolower(static_cast<unsigned char>(input)));
}
