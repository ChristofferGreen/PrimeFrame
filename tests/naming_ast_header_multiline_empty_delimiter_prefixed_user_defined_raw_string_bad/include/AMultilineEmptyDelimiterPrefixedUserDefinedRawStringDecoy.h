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

static constexpr auto DecoyUtf8RawTagged = u8R"(tag marker in u8
multiline empty raw literal)"_tag;
static constexpr auto DecoyWideRawTagged = LR"(tag marker in wide
multiline empty raw literal)"_tag;
static constexpr auto DecoyUtf16RawTagged = uR"(tag marker in u16
multiline empty raw literal)"_tag;
static constexpr auto DecoyUtf32RawTagged = UR"(tag marker in u32
multiline empty raw literal)"_tag;
using GoodAlias = int;
