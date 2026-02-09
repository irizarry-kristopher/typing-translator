# typing-translator

A small, incremental C++ project that starts as a CLI “typing translator” and evolves toward a desktop/typing workflow.

Right now it:
- reads lines from `stdin`
- runs them through a translator module (currently a placeholder implementation)
- optionally logs each translation to a JSONL history file

This project is intentionally built in small steps to maintain a strong, readable git commit history.

## Safety / scope

This project only translates text the user explicitly provides (typed into the CLI/app or via an explicit action).  
It is **not** designed to capture system-wide keystrokes.

## Project layout

- `core/`  
  Reusable library code (translator interface + implementations, history store).
- `apps/cli/`  
  CLI application that uses `core/`.

## Build

Requirements:
- CMake (>= 3.20)
- A C++17 compiler (g++/clang++)

```bash
cmake -S . -B build
cmake --build build -j

