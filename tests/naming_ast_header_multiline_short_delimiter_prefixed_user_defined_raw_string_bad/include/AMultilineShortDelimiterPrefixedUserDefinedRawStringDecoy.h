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

static constexpr auto DecoyUtf8RawTagged = u8R"x(tag marker in u8
multiline short raw literal)x"_tag;
static constexpr auto DecoyWideRawTagged = LR"w(tag marker in wide
multiline short raw literal)w"_tag;
static constexpr auto DecoyUtf16RawTagged = uR"u(tag marker in u16
multiline short raw literal)u"_tag;
static constexpr auto DecoyUtf32RawTagged = UR"v(tag marker in u32
multiline short raw literal)v"_tag;
using GoodAlias = int;
