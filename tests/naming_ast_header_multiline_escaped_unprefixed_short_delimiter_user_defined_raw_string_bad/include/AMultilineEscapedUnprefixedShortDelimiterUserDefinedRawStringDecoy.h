#pragma once

#include <cstddef>

constexpr std::size_t operator"" _tag(const char* text, std::size_t size) {
  (void)text;
  return size;
}

static constexpr auto DecoyEscapedRawTagged = R"x(\x74\x61\x67 marker in escaped plain
multiline unprefixed short raw literal)x"_tag;
using GoodAlias = int;
