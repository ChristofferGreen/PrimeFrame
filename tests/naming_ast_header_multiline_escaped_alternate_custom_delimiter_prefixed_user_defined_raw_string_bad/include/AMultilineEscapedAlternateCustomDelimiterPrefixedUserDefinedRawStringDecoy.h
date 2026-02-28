#pragma once

#include <cstddef>

constexpr std::size_t operator"" _tag(const char8_t* text, std::size_t size) {
  (void)text;
  return size;
}

constexpr std::size_t operator"" _tag(const wchar_t* text, std::size_t size) {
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

static constexpr auto DecoyUtf8EscapedRawTagged = u8R"xyz(\x74\x61\x67 marker in escaped u8
multiline xyz raw literal)xyz"_tag;
static constexpr auto DecoyWideEscapedRawTagged = LR"wide2(\x74\x61\x67 marker in escaped wide2
multiline wide2 raw literal)wide2"_tag;
static constexpr auto DecoyUtf16EscapedRawTagged = uR"u16x(\x74\x61\x67 marker in escaped u16x
multiline u16x raw literal)u16x"_tag;
static constexpr auto DecoyUtf32EscapedRawTagged = UR"u32x(\u0074\u0061\u0067 marker in escaped u32x
multiline u32x raw literal)u32x"_tag;
using GoodAlias = int;
