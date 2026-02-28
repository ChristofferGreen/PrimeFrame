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

static constexpr auto DecoyUtf8Tagged = u8"x"_tag;
static constexpr auto DecoyWideRawTagged = LR"(x)"_tag;
static constexpr auto DecoyUtf16Tagged = u"x"_tag;
static constexpr auto DecoyUtf32RawTagged = UR"(x)"_tag;
using GoodAlias = int;
