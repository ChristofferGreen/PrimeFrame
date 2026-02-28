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

static constexpr auto DecoyUtf8RawTagged = u8R"xyz(tag marker in u8
multiline xyz raw literal)xyz"_tag;
static constexpr auto DecoyWideRawTagged = LR"wide2(tag marker in wide2
multiline wide2 raw literal)wide2"_tag;
static constexpr auto DecoyUtf16RawTagged = uR"u16x(tag marker in u16x
multiline u16x raw literal)u16x"_tag;
static constexpr auto DecoyUtf32RawTagged = UR"u32x(tag marker in u32x
multiline u32x raw literal)u32x"_tag;
using GoodAlias = int;
