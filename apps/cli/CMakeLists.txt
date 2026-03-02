add_executable(typing_translator_cli
  src/main.cpp
)

target_link_libraries(typing_translator_cli
  PRIVATE typing_translator_core
)

target_compile_features(typing_translator_cli PRIVATE cxx_std_17)
