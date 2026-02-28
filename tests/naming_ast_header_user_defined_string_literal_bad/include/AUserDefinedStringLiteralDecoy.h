#pragma once

#include <cstddef>

constexpr std::size_t operator"" _tag(const char* text, std::size_t size) {
  (void)text;
  return size;
}

static constexpr auto DecoyTagged = "x"_tag;
static constexpr auto DecoyRawTagged = R"(x)"_tag;
using GoodAlias = int;
