cmake_minimum_required(VERSION 3.20)
project(PrimeFrame VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_DEBUG_POSTFIX "-debug")
set(CMAKE_RELEASE_POSTFIX "-release")
set(CMAKE_RELWITHDEBINFO_POSTFIX "-relwithdebinfo")
set(CMAKE_MINSIZEREL_POSTFIX "-minsizerel")

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

function(pf_require_cxx23 target)
  if(CMAKE_CXX_COMPILE_FEATURES)
    target_compile_features(${target} PUBLIC cxx_std_23)
  else()
    message(WARNING "CMake lacks feature metadata for ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}; falling back to CXX_STANDARD on target ${target}.")
    set_property(TARGET ${target} PROPERTY CXX_STANDARD 23)
    set_property(TARGET ${target} PROPERTY CXX_STANDARD_REQUIRED ON)
    set_property(TARGET ${target} PROPERTY CXX_EXTENSIONS OFF)
  endif()
endfunction()

set(PRIMEFRAME_SOURCES
  src/PrimeFrame.cpp
  src/Benchmark.cpp
  src/Frame.cpp
  src/Layout.cpp
  src/Theme.cpp
  src/TextShaping.cpp
  src/Focus.cpp
  src/Events.cpp
  src/Flatten.cpp
)

add_library(PrimeFrame ${PRIMEFRAME_SOURCES})

target_include_directories(PrimeFrame
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

pf_require_cxx23(PrimeFrame)

option(PRIMEFRAME_BUILD_TESTS "Build PrimeFrame tests" ON)
if(PRIMEFRAME_BUILD_TESTS)
  enable_testing()

  add_executable(PrimeFrame_tests
    tests/unit/test_main.cpp
    tests/unit/test_frame.cpp
    tests/unit/test_layout.cpp
    tests/unit/test_theme.cpp
    tests/unit/test_events.cpp
    tests/unit/test_focus.cpp
    tests/unit/test_flatten.cpp
    tests/unit/test_text_shaping.cpp
    tests/unit/test_benchmark.cpp
  )
  target_link_libraries(PrimeFrame_tests PRIVATE PrimeFrame)
  target_include_directories(PrimeFrame_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
  pf_require_cxx23(PrimeFrame_tests)
  add_test(NAME PrimeFrame_tests COMMAND $<TARGET_FILE:PrimeFrame_tests>)
  add_test(NAME PrimeFrame_naming_policy
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/scripts/check_naming.sh ${CMAKE_CURRENT_SOURCE_DIR})
  add_test(NAME PrimeFrame_naming_policy_bad_fixture
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/scripts/check_naming.sh ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_bad)
  set_tests_properties(PrimeFrame_naming_policy_bad_fixture PROPERTIES WILL_FAIL TRUE)
  add_test(NAME PrimeFrame_naming_policy_good_fixture
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/scripts/check_naming.sh ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_good)
  add_test(NAME PrimeFrame_naming_policy_ast_good_fixture
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/scripts/check_naming.sh
                   ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_good
                   --ast
                   --compile-commands
                   ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_good/compile_commands_fixture.json)
  add_test(NAME PrimeFrame_naming_policy_ast_bad_fixture
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/scripts/check_naming.sh
                   ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_bad
                   --ast
                   --compile-commands
                   ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_bad/compile_commands_fixture.json)
  set_tests_properties(PrimeFrame_naming_policy_ast_bad_fixture PROPERTIES WILL_FAIL TRUE)
  add_test(NAME PrimeFrame_naming_policy_ast_only_good_fixture
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/scripts/check_naming.sh
                   ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_good
                   --ast
                   --ast-only
                   --compile-commands
                   ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_good/compile_commands_fixture.json)
  add_test(NAME PrimeFrame_naming_policy_ast_only_bad_fixture
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/scripts/check_naming.sh
                   ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_bad
                   --ast
                   --ast-only
                   --compile-commands
                   ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_bad/compile_commands_fixture.json)
  set_tests_properties(PrimeFrame_naming_policy_ast_only_bad_fixture PROPERTIES WILL_FAIL TRUE)
  add_test(NAME PrimeFrame_naming_policy_ast_only_header_attr_bad
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/scripts/check_naming.sh
                   ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_attribution_bad
                   --ast
                   --ast-only
                   --compile-commands
                   ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_attribution_bad/compile_commands_fixture.json)
  set_tests_properties(PrimeFrame_naming_policy_ast_only_header_attr_bad PROPERTIES WILL_FAIL TRUE)
  add_test(NAME PrimeFrame_naming_policy_ast_header_tiebreak
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_tiebreak_bad/assert_tiebreak.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_comment_strip
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_comment_strip_bad/assert_comment_stripped.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_block_comment
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_block_comment_bad/assert_block_comment.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_trailing_comment
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_trailing_comment_bad/assert_trailing_comment.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_string_literal
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_string_literal_bad/assert_string_literal.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_raw_string_literal
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_raw_string_literal_bad/assert_raw_string_literal.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_prefixed_string_literal
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_prefixed_string_literal_bad/assert_prefixed_string_literal.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_split_string_literal
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_split_string_literal_bad/assert_split_string_literal.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_utf_prefixed_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_utf_prefixed_raw_string_bad/assert_utf_prefixed_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_escaped_quote_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_escaped_quote_string_bad/assert_escaped_quote_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_encoded_escape_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_encoded_escape_string_bad/assert_encoded_escape_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_cross_width_escaped_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_cross_width_escaped_string_bad/assert_cross_width_escaped_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_utf16_utf32_prefixed_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_utf16_utf32_prefixed_raw_string_bad/assert_utf16_utf32_prefixed_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_prefixed_character_literal
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_prefixed_character_literal_bad/assert_prefixed_character_literal.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multichar_character_literal
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multichar_character_literal_bad/assert_multichar_character_literal.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_numeric_literal_fragment
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_numeric_literal_fragment_bad/assert_numeric_literal_fragment.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_float_exponent_literal
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_float_exponent_literal_bad/assert_float_exponent_literal.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_user_defined_numeric_literal
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_user_defined_numeric_literal_bad/assert_user_defined_numeric_literal.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_user_defined_string_literal
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_user_defined_string_literal_bad/assert_user_defined_string_literal.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_user_defined_character_literal
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_user_defined_character_literal_bad/assert_user_defined_character_literal.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_prefixed_user_defined_string_literal
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_prefixed_user_defined_string_literal_bad/assert_prefixed_user_defined_string_literal.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_prefixed_user_defined_character_literal
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_prefixed_user_defined_character_literal_bad/assert_prefixed_user_defined_character_literal.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_escaped_prefixed_user_defined_character_literal
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_escaped_prefixed_user_defined_character_literal_bad/assert_escaped_prefixed_user_defined_character_literal.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_escaped_prefixed_user_defined_string_literal
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_escaped_prefixed_user_defined_string_literal_bad/assert_escaped_prefixed_user_defined_string_literal.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_custom_delimiter_prefixed_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_custom_delimiter_prefixed_user_defined_raw_string_bad/assert_custom_delimiter_prefixed_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_escaped_custom_delimiter_prefixed_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_escaped_custom_delimiter_prefixed_user_defined_raw_string_bad/assert_escaped_custom_delimiter_prefixed_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_alternate_custom_delimiter_prefixed_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_alternate_custom_delimiter_prefixed_user_defined_raw_string_bad/assert_alternate_custom_delimiter_prefixed_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_short_delimiter_prefixed_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_short_delimiter_prefixed_user_defined_raw_string_bad/assert_short_delimiter_prefixed_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_empty_delimiter_prefixed_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_empty_delimiter_prefixed_user_defined_raw_string_bad/assert_empty_delimiter_prefixed_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_empty_delimiter_prefixed_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_empty_delimiter_prefixed_user_defined_raw_string_bad/assert_multiline_empty_delimiter_prefixed_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_custom_delimiter_prefixed_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_custom_delimiter_prefixed_user_defined_raw_string_bad/assert_multiline_custom_delimiter_prefixed_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_short_delimiter_prefixed_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_short_delimiter_prefixed_user_defined_raw_string_bad/assert_multiline_short_delimiter_prefixed_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_alternate_custom_delimiter_prefixed_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_alternate_custom_delimiter_prefixed_user_defined_raw_string_bad/assert_multiline_alternate_custom_delimiter_prefixed_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_custom_delimiter_prefixed_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_custom_delimiter_prefixed_user_defined_raw_string_bad/assert_multiline_escaped_custom_delimiter_prefixed_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_short_delimiter_prefixed_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_short_delimiter_prefixed_user_defined_raw_string_bad/assert_multiline_escaped_short_delimiter_prefixed_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_alternate_custom_delimiter_prefixed_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_alternate_custom_delimiter_prefixed_user_defined_raw_string_bad/assert_multiline_escaped_alternate_custom_delimiter_prefixed_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_empty_delimiter_prefixed_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_empty_delimiter_prefixed_user_defined_raw_string_bad/assert_multiline_escaped_empty_delimiter_prefixed_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_utf_prefixed_empty_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_utf_prefixed_empty_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_utf_prefixed_empty_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_wide_prefixed_empty_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_wide_prefixed_empty_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_wide_prefixed_empty_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_empty_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_empty_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_empty_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_short_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_short_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_short_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_dual_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_dual_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_dual_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_mixed_length_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_mixed_length_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_mixed_length_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_tri_length_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_tri_length_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_tri_length_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_case_variant_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_case_variant_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_case_variant_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_dual_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_dual_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_dual_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_tri_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_tri_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_tri_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_quad_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_quad_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_quad_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_penta_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_penta_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_penta_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_hexa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_hexa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_hexa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_septa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_septa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_septa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_octa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_octa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_octa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_nona_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_nona_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_nona_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_deca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_deca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_deca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_hendeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_hendeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_hendeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_dodeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_dodeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_dodeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_trideca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_trideca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_trideca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_tetradeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_tetradeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_tetradeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_pentadeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_pentadeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_pentadeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_hexadeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_hexadeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_hexadeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_heptadeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_heptadeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_heptadeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_octadeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_octadeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_octadeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_enneadeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_enneadeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_enneadeca_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_icosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_icosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_icosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_henicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_henicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_henicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_docosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_docosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_docosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_tricosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_tricosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_tricosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_tetraicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_tetraicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_tetraicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_pentaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_pentaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_pentaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_hexaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_hexaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_hexaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_heptaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_heptaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_heptaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_octaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_octaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_octaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_nonaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_nonaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_nonaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_decaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_decaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_decaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_hendecaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_hendecaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_hendecaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_dodecaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_dodecaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_dodecaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_tridecaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_tridecaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_tridecaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
  add_test(NAME PrimeFrame_naming_policy_ast_header_multiline_escaped_unprefixed_tetradecaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string
           COMMAND /bin/bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/naming_ast_header_multiline_escaped_unprefixed_tetradecaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string_bad/assert_multiline_escaped_unprefixed_tetradecaicosa_family_mixed_length_case_variant_with_digit_alternate_custom_delimiter_user_defined_raw_string.sh)
endif()

option(PRIMEFRAME_BUILD_BENCHMARKS "Build PrimeFrame benchmark app" ON)
if(PRIMEFRAME_BUILD_BENCHMARKS)
  add_executable(primeframe_bench benchmarks/primeframe_bench.cpp)
  target_link_libraries(primeframe_bench PRIVATE PrimeFrame)
  target_include_directories(primeframe_bench PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
  pf_require_cxx23(primeframe_bench)
endif()

option(PRIMEFRAME_BUILD_EXAMPLES "Build PrimeFrame example apps" OFF)
if(PRIMEFRAME_BUILD_EXAMPLES)
  include(FetchContent)

  option(PRIMEFRAME_PRIMEMANIFEST_ENABLE_FONTS "Enable PrimeManifest font rendering for examples" ON)
  set(PRIMEFRAME_PRIMEMANIFEST_GIT_TAG "master" CACHE STRING "PrimeManifest git tag or commit")

  set(PRIMEMANIFEST_BUILD_TESTS OFF CACHE BOOL "Build PrimeManifest tests" FORCE)
  set(PRIMEMANIFEST_ENABLE_FONTS ${PRIMEFRAME_PRIMEMANIFEST_ENABLE_FONTS} CACHE BOOL "Enable PrimeManifest fonts" FORCE)
  set(PRIMEMANIFEST_BUILD_EXAMPLES OFF CACHE BOOL "Build PrimeManifest examples" FORCE)

  FetchContent_Declare(
    PrimeManifest
    GIT_REPOSITORY git@github.com:ChristofferGreen/PrimeManifest.git
    GIT_TAG ${PRIMEFRAME_PRIMEMANIFEST_GIT_TAG}
  )
  FetchContent_MakeAvailable(PrimeManifest)

  add_library(PrimeFramePrimeManifestAdapter src/PrimeManifestAdapter.cpp)
  target_include_directories(PrimeFramePrimeManifestAdapter
    PUBLIC
      $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
      $<INSTALL_INTERFACE:include>
  )
  target_link_libraries(PrimeFramePrimeManifestAdapter PUBLIC PrimeFrame PrimeManifest)
  pf_require_cxx23(PrimeFramePrimeManifestAdapter)

  if(PRIMEFRAME_BUILD_TESTS)
    target_sources(PrimeFrame_tests PRIVATE tests/unit/test_primemanifest_adapter.cpp)
    target_link_libraries(PrimeFrame_tests PRIVATE PrimeFramePrimeManifestAdapter)
  endif()

  add_executable(primeframe_render_demo examples/primeframe_render_demo.cpp)
  target_link_libraries(primeframe_render_demo PRIVATE PrimeFramePrimeManifestAdapter PrimeManifest)
  if(DEFINED primemanifest_SOURCE_DIR)
    file(GLOB_RECURSE PRIMEFRAME_PM_FONTS
      "${primemanifest_SOURCE_DIR}/*.ttf"
      "${primemanifest_SOURCE_DIR}/*.otf"
      "${primemanifest_SOURCE_DIR}/*.ttc"
      "${primemanifest_SOURCE_DIR}/*.otc"
    )
    if(PRIMEFRAME_PM_FONTS)
      list(GET PRIMEFRAME_PM_FONTS 0 PRIMEFRAME_PM_FONT_SAMPLE)
      get_filename_component(PRIMEFRAME_PM_FONT_DIR "${PRIMEFRAME_PM_FONT_SAMPLE}" DIRECTORY)
      target_compile_definitions(primeframe_render_demo PRIVATE
        PRIMEFRAME_BUNDLED_FONT_DIR=\"${PRIMEFRAME_PM_FONT_DIR}\"
        PRIMEFRAME_HAS_BUNDLED_FONT=1
      )
    else()
      target_compile_definitions(primeframe_render_demo PRIVATE PRIMEFRAME_HAS_BUNDLED_FONT=0)
    endif()
  else()
    target_compile_definitions(primeframe_render_demo PRIVATE PRIMEFRAME_HAS_BUNDLED_FONT=0)
  endif()
  pf_require_cxx23(primeframe_render_demo)
endif()
