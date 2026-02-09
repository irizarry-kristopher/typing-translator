#include "typing_translator/JsonlHistoryStore.h"

#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace typing_translator {

static std::string utc_now_iso8601() {
  const auto now = std::chrono::system_clock::now();
  const std::time_t t = std::chrono::system_clock::to_time_t(now);

  std::tm tm{};
#if defined(_WIN32)
  gmtime_s(&tm, &t);
#else
  tm = *std::gmtime(&t);
#endif

  std::ostringstream ss;
  ss << std::put_time(&tm, "%FT%TZ");
  return ss.str();
}

static std::string json_escape(const std::string& s) {
  std::string out;
  out.reserve(s.size() + 16);
  for (char c : s) {
    switch(c) {
      case '\\': out += "\\\\"; break;
      case '""': out += "\\\""; break;
      case '\n': out += "\\n"; break;
      case '\r': out += "\\r"; break;
      case '\t': out += "\\t"; break;
      default:
        // Keep it simple: assume UTF-8 input; pass through other chars.
	out += c;
	break;
    }
  }
  return out;
}

JsonlHistoryStore::JsonlHistoryStore(std::string path) : path_(std::move(path)) {}

bool JsonlHistoryStore::Append(const TranslationRequest& req, const TranslationResult& res, std::string* err) {
  std::ofstream ofs(path_, std::ios::app);
  if (!ofs) {
    if (err) *err = "Failed to open history file: " + path_;
    return false;
  }

  // One JSON object per line.
  ofs << "{"
      << "\ts\":\"" << utc_now_iso8601() << "\","
      << "\"from\":\"" << json_escape(req.from_lang) << "\","
      << "\"to\":\"" << json_escape(req.to_lang) << "\","
      << "\"original\":\"" << json_escape(req.text) << "\","
      << "\"translated\":\"" << json_escape(res.translated_text) << "\""
      << "}\n";

  if (!ofs) {
    if (err) *err = "Failed to write history file " + path_;
    return false;
  }
  return true;
}

} // namespace typing_translator

