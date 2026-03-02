#include <iostream>
#include <string>
#include <memory>
#include <cstdlib>

#include "typing_translator/PlaceholderTranslator.h"
#include "typing_translator/Translator.h"
#include "typing_translator/JsonlHistoryStore.h"
#include "typing_translator/GoogleTranslateV2Translator.h"

static void print_usage(const char* prog) {
  std::cout
    << "Usage: " << prog << " [--from <lang>] [--to <lang>] [--history <path>] [--no-store]\n"
    << "\n"
    << "Options:\n"
    << "  --from <lang>      Source language (default: auto)\n"
    << "  --to <lang>        Target language (defualt: en)\n"
    << "  --history <path>   Write translation as JSONL (default: history.jsonl)\n"
    << "  --no-store         Disable writing history\n"
    << "  -h, --help         Show this help message\n"
    << "\n"
    << "Examples:\n"
    << "  " << prog << " --from en --to es\n"
    << "  " << prog << " --from en --to es --history out.json\n"
    << "  " << prog << " --no-store\n";
}


static std::unique_ptr<typing_translator::ITranslator> make_translator() {
  const char* key = std::getenv("GOOGLE_TRANSLATE_API_KEY");
  if (key && *key) {
    return std::make_unique<typing_translator::GoogleTranslateV2Translator>(std::string(key));
  }
  return std::make_unique<typing_translator::PlaceholderTranslator>();
}

int main(int argc, char** argv) {
  typing_translator::TranslationRequest req;
  req.from_lang = "auto";
  req.to_lang = "en";

  std::string history_path = "history.jsonl";
  bool store_history = true;

  for (int i = 1; i < argc; i++) {
    std::string arg = argv[i];
    if (arg == "--from" && i + 1 < argc) {
      req.from_lang = argv[++i];
    } else if (arg == "--to" && i + 1 < argc) {
      req.to_lang = argv[++i];
    } else if (arg == "--history" && i + 1 < argc) {
      history_path = argv[++i];
    } else if (arg == "--no-store") {
      store_history = false;
    } else if (arg == "-h" || arg == "--help") {
      print_usage(argv[0]);
      return 0;
    } else {
      std::cerr << "Unknown arg: " << arg << "\n";
      print_usage(argv[0]);
      return 2;
    }
  }
  
  auto translator = make_translator();  
  std::unique_ptr<typing_translator::IHistoryStore> history;
  if (store_history) {
    history = std::make_unique<typing_translator::JsonlHistoryStore>(history_path);
  }

  std::cout << "typing-translator (CLI)\n";
  std::cout << "from=" << req.from_lang << " to=" << req.to_lang << "\n";
  std::cout << "Type text and press Enter (Ctrl+D to quit).\n\n";

  std::string line;
  while (std::getline(std::cin, line)) {
    req.text = line;
    const auto out = translator->Translate(req);
    if (history) {
      std::string err;
      if (!history->Append(req, out, &err)) {
        std::cerr << "history warning: " << err << "\n";
      }
    }
    std::cout << out.translated_text << "\n";
  }

  std::cout << "\nBye.\n";
  return 0;
}

