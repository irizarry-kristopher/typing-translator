# typing-translator

A small, incremental C++ project that starts as a CLI “typing translator” and evolves toward a desktop/typing workflow.

Right now it:
- reads lines from `stdin`
- translates each line
- optionally logs each translation to a JSONL history file (one JSON object per line)

## Safety / scope
This project only translates text the user explicitly provides (typed into the CLI/app or piped in).
It is **not** designed to capture system-wide keystrokes.

## Project layout
- `core/` — reusable library code (translator interface + implementations, history store)
- `apps/cli/` — CLI application that uses `core/`

## Build

### Requirements
- CMake (>= 3.20)
- A C++17 compiler (g++/clang++)
- libcurl (used by the Google Translate backend)

#### Fedora
```bash
sudo dnf install -y cmake gcc-c++ libcurl-devel
```

### Compile
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

## Usage (CLI)

Show help:
```bash
./build/apps/cli/typing_translator_cli --help
```

Translate English → Spanish (Google backend):
```bash
export GOOGLE_TRANSLATE_API_KEY="YOUR_API_KEY"
echo "hello world" | ./build/apps/cli/typing_translator_cli --from en --to es --no-store
```

Interactive mode:
```bash
export GOOGLE_TRANSLATE_API_KEY="YOUR_API_KEY"
./build/apps/cli/typing_translator_cli --from auto --to es
# Type a line, press Enter. Ctrl+D to quit.
```

## Language selection (`--from`, `--to`)
- `--from <lang>`: source language code (default: `auto`)
- `--to <lang>`: target language code (default: `en`)

Examples:
```bash
# Spanish -> English
echo "hola mundo" | ./build/apps/cli/typing_translator_cli --from es --to en --no-store

# Auto-detect -> Japanese
echo "where is the train station?" | ./build/apps/cli/typing_translator_cli --from auto --to ja --no-store
```

To list supported languages for your Google project:
```bash
curl -s "https://translation.googleapis.com/language/translate/v2/languages?key=$GOOGLE_TRANSLATE_API_KEY&target=en"
```

## Google Cloud setup (Translation API v2)
1. Create/select a Google Cloud project
2. Enable billing
3. Enable the Cloud Translation API
4. Create an API key (restrict it to the Translation API if possible)
5. Set it in your environment:

```bash
export GOOGLE_TRANSLATE_API_KEY="YOUR_API_KEY"
```

⚠️ Never commit API keys. Prefer environment variables or a local file that is ignored by git.

## History logging (JSONL)
By default, the CLI appends one JSON object per line to `history.jsonl`.

Disable logging:
```bash
./build/apps/cli/typing_translator_cli --no-store
```

Change history path:
```bash
./build/apps/cli/typing_translator_cli --history out/history.jsonl
```

Example JSONL line:
```json
{"ts":"2026-03-01T12:34:56Z","from":"en","to":"es","original":"hello world","translated":"Hola Mundo"}
```

## Notes
- If `GOOGLE_TRANSLATE_API_KEY` is set, translations are sent to Google Cloud Translation API v2.
- If it is not set, the CLI falls back to a placeholder translator (it will echo: `[translated from->to] ...`).
