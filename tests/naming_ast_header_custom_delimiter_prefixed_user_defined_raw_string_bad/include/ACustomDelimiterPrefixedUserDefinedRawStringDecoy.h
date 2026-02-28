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

static constexpr auto DecoyUtf8RawTagged = u8R"pf(tag marker in u8 raw literal)pf"_tag;
static constexpr auto DecoyWideRawTagged = LR"wide(tag marker in wide raw literal)wide"_tag;
static constexpr auto DecoyUtf16RawTagged = uR"u16(tag marker in u16 raw literal)u16"_tag;
static constexpr auto DecoyUtf32RawTagged = UR"u32(tag marker in u32 raw literal)u32"_tag;
using GoodAlias = int;
