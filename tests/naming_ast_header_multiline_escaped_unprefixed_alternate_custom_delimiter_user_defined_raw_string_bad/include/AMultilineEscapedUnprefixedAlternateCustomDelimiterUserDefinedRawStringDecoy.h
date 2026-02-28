#pragma once

#include <cstddef>

constexpr std::size_t operator"" _tag(const char* text, std::size_t size) {
  (void)text;
  return size;
}

static constexpr auto DecoyEscapedRawTaggedPrimary = R"xyz(\x74\x61\x67 marker in escaped plain
multiline unprefixed alternate raw literal)xyz"_tag;
static constexpr auto DecoyEscapedRawTaggedSecondary = R"alt2(\x74\x61\x67 marker in escaped plain
multiline unprefixed alternate raw literal)alt2"_tag;
using GoodAlias = int;
