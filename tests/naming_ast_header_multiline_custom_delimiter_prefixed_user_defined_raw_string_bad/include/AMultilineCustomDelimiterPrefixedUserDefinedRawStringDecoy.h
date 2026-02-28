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

static constexpr auto DecoyUtf8RawTagged = u8R"pf(tag marker in u8
multiline custom raw literal)pf"_tag;
static constexpr auto DecoyWideRawTagged = LR"pf(tag marker in wide
multiline custom raw literal)pf"_tag;
static constexpr auto DecoyUtf16RawTagged = uR"pf(tag marker in u16
multiline custom raw literal)pf"_tag;
static constexpr auto DecoyUtf32RawTagged = UR"pf(tag marker in u32
multiline custom raw literal)pf"_tag;
using GoodAlias = int;
