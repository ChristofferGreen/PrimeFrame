#pragma once

#include <cstddef>

constexpr std::size_t operator"" _tag(const char* text, std::size_t size) {
  (void)text;
  return size;
}

static constexpr auto DecoyEscapedRawTaggedLen1 = R"x(\x74\x61\x67 marker in escaped plain
multiline tri-length raw literal)x"_tag;
static constexpr auto DecoyEscapedRawTaggedLen3 = R"xyz(\x74\x61\x67 marker in escaped plain
multiline tri-length raw literal)xyz"_tag;
static constexpr auto DecoyEscapedRawTaggedLen9 = R"lengthmix(\u0074\u0061\u0067 marker in escaped plain
multiline tri-length raw literal)lengthmix"_tag;
using GoodAlias = int;
