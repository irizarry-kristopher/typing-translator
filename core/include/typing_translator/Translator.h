#pragma once

#include <string>

namespace typing_translator {

struct TranslationRequest {
  std::string text;
  std::string from_lang = "auto";
  std::string to_lang = "en";
};

struct TranslationResult {
  std::string translated_text;
};

class ITranslator {
public:
  virtual ~ITranslator() = default;
  virtual TranslationResult Translate(const TranslationRequest& req) = 0;
};

} // namespace typing_translator

