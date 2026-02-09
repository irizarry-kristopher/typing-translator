#include <iostream>
#include <string>

#include "typing_translator/PlaceholderTranslator.h"
#include "typing_translator/Translator.h"

static void print_usage(const char* prog) {
  std::cout
    << "Usage: " << prog << "[--from <lang>] [--to <lang>]\n"
    << "Example: " << prog << " --from en --to es\n";
}

int main(int argc, char** argv) {
  typing_translator::TranslationRequest req;
  req.from_lang = "auto";
  req.to_lang = "en";

  for (int i = 1; i < argc; i++) {
    std::string arg = argv[i];
    if (arg == "--from" && i + 1 < argc) {
      req.from_lang = argv[++i];
    } else if (arg == "--to" && i + 1 < argc) {
      req.to_lang = argv[++i];
    } else if (arg == "-h" || arg == "--help") {
      print_usage(argv[0]);
      return 0;
    } else {
      std::cerr << "Unknown arg: " << arg << "\n";
      print_usage(argv[0]);
      return 2;
    }
  }

  typing_translator::PlaceholderTranslator translator;

  std::cout << "typing-translator (CLI)\n";
  std::cout << "from=" << req.from_lang << " to=" << req.to_lang << "\n";
  std::cout << "Type text and press Enter (Ctrl+D to quit).\n\n";

  std::string line;
  while (std::getline(std::cin, line)) {
    req.text = line;
    const auto out = translator.Translate(req);
    std::cout << out.translated_text << "\n";
  }

  std::cout << "\nBye.\n";
  return 0;
}

