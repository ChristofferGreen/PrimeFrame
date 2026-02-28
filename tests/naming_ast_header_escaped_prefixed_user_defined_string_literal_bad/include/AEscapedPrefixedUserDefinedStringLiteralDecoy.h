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

static constexpr auto DecoyUtf8EscapedTagged = u8"\x78"_tag;
static constexpr auto DecoyWideRawEscapedTagged = LR"(\x78)"_tag;
static constexpr auto DecoyUtf16EscapedTagged = u"\x78"_tag;
static constexpr auto DecoyUtf32RawEscapedTagged = UR"(\u0078)"_tag;
using GoodAlias = int;
