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

static constexpr auto DecoyUtf8EscapedRawTagged = u8R"x(\x74\x61\x67 marker in escaped u8
multiline short raw literal)x"_tag;
static constexpr auto DecoyWideEscapedRawTagged = LR"w(\x74\x61\x67 marker in escaped wide
multiline short raw literal)w"_tag;
static constexpr auto DecoyUtf16EscapedRawTagged = uR"u(\x74\x61\x67 marker in escaped u16
multiline short raw literal)u"_tag;
static constexpr auto DecoyUtf32EscapedRawTagged = UR"v(\u0074\u0061\u0067 marker in escaped u32
multiline short raw literal)v"_tag;
using GoodAlias = int;
