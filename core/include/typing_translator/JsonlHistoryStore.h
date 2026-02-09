#pragma once

#include <string>
#include "typing_translator/HistoryStore.h"

namespace typing_translator {

class JsonlHistoryStore : public IHistoryStore {
public:
  explicit JsonlHistoryStore(std::string path);

  bool Append(const TranslationRequest& req, const TranslationResult& res, std::string* err) override;

  const std::string& path() const {return path_; }

private:
  std::string path_;
};

} // namespace typing_translator

