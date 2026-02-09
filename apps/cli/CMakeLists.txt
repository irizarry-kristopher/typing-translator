add_executable(typing_translator_cli
  src/main.cpp
)

target_link_libraries(typing_translator_cli PRIVATE typing_translator_core)

