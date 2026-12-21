set(TEST_NAMES
    test_tokenizer
    test_formats
    test_search
    test_spellchecker
    test_print)

foreach(name IN LISTS TEST_NAMES)
    add_executable(${name} ${name}.cpp)
    target_link_libraries(${name} PRIVATE searcheng)
    target_compile_options(${name} PRIVATE -Wall -Wextra)
    target_compile_definitions(${name} PRIVATE TEST_DATA_DIR="${PROJECT_SOURCE_DIR}/data")
    add_test(NAME ${name} COMMAND ${name})
endforeach()