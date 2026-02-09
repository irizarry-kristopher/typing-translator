#pragma once

#include "typing_translator/Translator.h"

namespace typing_translator {
  
  // Temporary implementation so everything builds end-to-end.
  // Later you can swap this for an API-backed translator, offline model, etc.
  class PlaceholderTranslator : public ITranslator {
  public:
    TranslationResult Translate(const TranslationRequest& req) override;
  };

} // namespace typing_translator

