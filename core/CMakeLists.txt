add_library(typing_translator_core
	src/PlaceholderTranslator.cpp
	src/JsonlHistoryStore.cpp
)

target_include_directories(typing_translator_core
	PUBLIC
	$(CMAKE_CURRENT_SOURCE_DIR)/include
)

target_compile_features(typing_translator_core PUBLIC cxx_std_17)

