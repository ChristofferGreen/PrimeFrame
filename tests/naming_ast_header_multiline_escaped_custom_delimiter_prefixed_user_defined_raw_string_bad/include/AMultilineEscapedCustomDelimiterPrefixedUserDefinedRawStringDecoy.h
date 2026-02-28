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

static constexpr auto DecoyUtf8EscapedRawTagged = u8R"pf(\x74\x61\x67 marker in escaped u8
multiline custom raw literal)pf"_tag;
static constexpr auto DecoyWideEscapedRawTagged = LR"wide(\x74\x61\x67 marker in escaped wide
multiline custom raw literal)wide"_tag;
static constexpr auto DecoyUtf16EscapedRawTagged = uR"u16(\x74\x61\x67 marker in escaped u16
multiline custom raw literal)u16"_tag;
static constexpr auto DecoyUtf32EscapedRawTagged = UR"u32(\u0074\u0061\u0067 marker in escaped u32
multiline custom raw literal)u32"_tag;
using GoodAlias = int;
