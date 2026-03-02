#include "typing_translator/GoogleTranslateV2Translator.h"

#include <curl/curl.h>
#include <stdexcept>
#include <string>
#include <utility>

namespace typing_translator {

static size_t write_cb(char* ptr, size_t size, size_t nmemb, void* userdata) {
  auto* out = static_cast<std::string*>(userdata);
  out->append(ptr, size * nmemb);
  return size * nmemb;
}

// Super small JSON “extractor” for:  "translatedText": "..."
static std::string extract_translated_text(const std::string& json) {
  const std::string key = "\"translatedText\"";
  size_t k = json.find(key);
  if (k == std::string::npos) return {};
  size_t colon = json.find(':', k + key.size());
  if (colon == std::string::npos) return {};
  size_t first_quote = json.find('"', colon + 1);
  if (first_quote == std::string::npos) return {};

  std::string out;
  out.reserve(256);

  // parse JSON string with basic escapes
  for (size_t i = first_quote + 1; i < json.size(); i++) {
    char c = json[i];
    if (c == '"') break;
    if (c == '\\') {
      if (i + 1 >= json.size()) break;
      char e = json[++i];
      switch (e) {
        case '"': out.push_back('"'); break;
        case '\\': out.push_back('\\'); break;
        case '/': out.push_back('/'); break;
        case 'b': out.push_back('\b'); break;
        case 'f': out.push_back('\f'); break;
        case 'n': out.push_back('\n'); break;
        case 'r': out.push_back('\r'); break;
        case 't': out.push_back('\t'); break;
        // NOTE: not handling \uXXXX in this MVP
        default: out.push_back(e); break;
      }
    } else {
      out.push_back(c);
    }
  }
  return out;
}

GoogleTranslateV2Translator::GoogleTranslateV2Translator(std::string api_key)
    : api_key_(std::move(api_key)) {}

TranslationResult GoogleTranslateV2Translator::Translate(const TranslationRequest& req) {
  TranslationResult out;

  if (api_key_.empty()) {
    out.translated_text = "[google] missing api key";
    return out;
  }

  CURL* curl = curl_easy_init();
  if (!curl) {
    out.translated_text = "[google] curl init failed";
    return out;
  }

  std::string response;
  long http_code = 0;

  // endpoint includes key
  std::string url =
      "https://translation.googleapis.com/language/translate/v2?key=" + api_key_;

  // URL-encode q
  char* q_esc = curl_easy_escape(curl, req.text.c_str(), (int)req.text.size());
  if (!q_esc) {
    curl_easy_cleanup(curl);
    out.translated_text = "[google] failed to encode text";
    return out;
  }

  // Build x-www-form-urlencoded body
  // If from_lang == "auto", omit source (lets Google detect)
  std::string body = "q=" + std::string(q_esc) +
                     "&target=" + req.to_lang +
                     "&format=text";
  if (!req.from_lang.empty() && req.from_lang != "auto") {
    body += "&source=" + req.from_lang;
  }

  curl_free(q_esc);

  struct curl_slist* headers = nullptr;
  headers = curl_slist_append(headers, "Content-Type: application/x-www-form-urlencoded");

  curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
  curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
  curl_easy_setopt(curl, CURLOPT_POST, 1L);
  curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.c_str());
  curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, (long)body.size());
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

  // reasonable defaults
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 20L);

  CURLcode rc = curl_easy_perform(curl);
  if (rc == CURLE_OK) {
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
  }

  curl_slist_free_all(headers);
  curl_easy_cleanup(curl);

  if (rc != CURLE_OK) {
    out.translated_text = std::string("[google] request failed: ") + curl_easy_strerror(rc);
    return out;
  }
  if (http_code != 200) {
    out.translated_text = "[google] http " + std::to_string(http_code) + " response: " + response;
    return out;
  }

  std::string translated = extract_translated_text(response);
  if (translated.empty()) {
    out.translated_text = "[google] could not parse translatedText. raw: " + response;
    return out;
  }

  out.translated_text = translated;
  return out;
}

} // namespace typing_translator
