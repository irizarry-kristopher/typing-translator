#pragma once

#include <string>
#include "typing_translator/Translator.h"

namespace typing_translator {

class IHistoryStore {
public:
  virtual ~IHistoryStore() = default;

  // Append one translation event. Returns false on failure and sets err.
  virtual bool Append(const TranslationRequest& req, const TranslationResult& res, std::string* err) = 0;
};

} // namespace typing_translator

