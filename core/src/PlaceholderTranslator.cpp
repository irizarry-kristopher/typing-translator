#include "typing_translator/PlaceholderTranslator.h"

namespace typing_translator {

TranslationResult PlaceholderTranslator::Translate(const TranslationRequest& req) {
  TranslationResult out;
  out.translated_text = "[translated " + req.from_lang + "->" + req.to_lang + "] " + req.text;
  return out;
}

} // namespace typing_translator

