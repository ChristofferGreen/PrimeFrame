#pragma once

#include <cstddef>

constexpr std::size_t operator"" _tag(const char* text, std::size_t size) {
  (void)text;
  return size;
}

static constexpr auto DecoyEscapedRawTaggedFirst = R"xyz(\x74\x61\x67 marker in escaped plain
multiline dual-alt raw literal)xyz"_tag;
static constexpr auto DecoyEscapedRawTaggedSecond = R"alt2(\u0074\u0061\u0067 marker in escaped plain
multiline dual-alt raw literal)alt2"_tag;
using GoodAlias = int;
