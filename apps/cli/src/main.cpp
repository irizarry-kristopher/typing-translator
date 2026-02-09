#include <iostream>
#include <string>

// Placeholder "translation": just wraps text.
// We'll replace this with a real translator module later.
static std::string translate_placeholder(const std::string& input) {
  return "[translated] " + input;
}

int main() {
  std::ios::sync_with_stdio(false);

  std::cout << "typing-translator (CLI)\n";
  std::cout << "Type with text and press Enter (Ctrl+D to quit). \n\n";

  std::string line;
  while (std::getline(std::cin, line)) {
    std::cout << translate_placeholder(line) << "\n";
  }

  std::cout << "\nBye.\n";
  return 0;
}

