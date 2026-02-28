#pragma once

#include <cstddef>

constexpr std::size_t operator"" _tag(const wchar_t* text, std::size_t size) {
  (void)text;
  return size;
}

static constexpr auto DecoyWideEscapedRawTagged = LR"(\x74\x61\x67 marker in escaped wide
multiline wide-prefixed empty raw literal)"_tag;
using GoodAlias = int;
