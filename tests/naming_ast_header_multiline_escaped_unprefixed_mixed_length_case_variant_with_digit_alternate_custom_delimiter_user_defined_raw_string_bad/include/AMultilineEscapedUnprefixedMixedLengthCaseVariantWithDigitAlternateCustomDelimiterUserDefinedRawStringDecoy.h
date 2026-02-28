#pragma once

#include <cstddef>

constexpr std::size_t operator"" _tag(const char* text, std::size_t size) {
  (void)text;
  return size;
}

static constexpr auto DecoyEscapedRawTaggedCaseLowerDigitShort = R"a1(\x74\x61\x67 marker in escaped plain
multiline mixed-length case-variant-with-digit raw literal)a1"_tag;
static constexpr auto DecoyEscapedRawTaggedCaseUpperDigitMedium = R"TAG1MIX(\x74\x61\x67 marker in escaped plain
multiline mixed-length case-variant-with-digit raw literal)TAG1MIX"_tag;
static constexpr auto DecoyEscapedRawTaggedCaseMixedDigitLong = R"Tag1LengthMix(\u0074\u0061\u0067 marker in escaped plain
multiline mixed-length case-variant-with-digit raw literal)Tag1LengthMix"_tag;
using GoodAlias = int;
