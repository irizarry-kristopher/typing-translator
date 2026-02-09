# typing-translator

Incremental project: start with a CLI translator, then evolve into a desktop app.

## MVP (current)
- Read text from stdin
- Output a "translated" version (placeholder for now)
- Store history for later (SQLite)

## Notes on saftey / scope
This project will only translate text the user explicitly provides (typed into the app / pasted / or user-initiated clipboard flow). No system-wide keystroke capture.
