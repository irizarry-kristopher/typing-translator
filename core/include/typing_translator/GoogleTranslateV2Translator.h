#pragma once

#include "typing_translator/Translator.h"
#include <string>

namespace typing_translator {

class GoogleTranslateV2Translator : public ITranslator {
public:
  explicit GoogleTranslateV2Translator(std::string api_key);

  TranslationResult Translate(const TranslationRequest& req) override;

private:
  std::string api_key_;
};

} // namespace typing_translator
