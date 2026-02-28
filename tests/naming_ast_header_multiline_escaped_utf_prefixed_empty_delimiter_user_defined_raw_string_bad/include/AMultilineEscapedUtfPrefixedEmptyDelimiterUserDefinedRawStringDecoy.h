#pragma once

#include <cstddef>

constexpr std::size_t operator"" _tag(const char8_t* text, std::size_t size) {
  (void)text;
  return size;
}

constexpr std::size_t operator"" _tag(const char16_t* text, std::size_t size) {
  (void)text;
  return size;
}

constexpr std::size_t operator"" _tag(const char32_t* text, std::size_t size) {
  (void)text;
  return size;
}

static constexpr auto DecoyUtf8EscapedRawTagged = u8R"(\x74\x61\x67 marker in escaped u8
multiline utf-prefixed empty raw literal)"_tag;
static constexpr auto DecoyUtf16EscapedRawTagged = uR"(\x74\x61\x67 marker in escaped u16
multiline utf-prefixed empty raw literal)"_tag;
static constexpr auto DecoyUtf32EscapedRawTagged = UR"(\u0074\u0061\u0067 marker in escaped u32
multiline utf-prefixed empty raw literal)"_tag;
using GoodAlias = int;
