#pragma once

constexpr unsigned int operator"" _tag(char8_t value) {
  return static_cast<unsigned int>(value);
}

constexpr unsigned int operator"" _tag(char16_t value) {
  return static_cast<unsigned int>(value);
}

constexpr unsigned int operator"" _tag(char32_t value) {
  return static_cast<unsigned int>(value);
}

constexpr unsigned int operator"" _tag(wchar_t value) {
  return static_cast<unsigned int>(value);
}

static constexpr auto DecoyUtf8EscapedTagged = u8'\x78'_tag;
static constexpr auto DecoyUtf16EscapedTagged = u'\x78'_tag;
static constexpr auto DecoyUtf32EscapedTagged = U'\u0078'_tag;
static constexpr auto DecoyWideEscapedTagged = L'\x78'_tag;
using GoodAlias = int;
