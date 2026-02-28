#pragma once

#include <cstddef>

constexpr std::size_t operator"" _tag(const char* text, std::size_t size) {
  (void)text;
  return size;
}

static constexpr auto DecoyFamilyAlphaCaseLowerDigitShort = R"a1(\x74\x61\x67 marker in escaped plain
multiline dual-family mixed-length case-variant-with-digit raw literal)a1"_tag;
static constexpr auto DecoyFamilyAlphaCaseUpperDigitMedium = R"TAG1MIX(\x74\x61\x67 marker in escaped plain
multiline dual-family mixed-length case-variant-with-digit raw literal)TAG1MIX"_tag;
static constexpr auto DecoyFamilyAlphaCaseMixedDigitLong = R"Tag1LengthMix(\u0074\u0061\u0067 marker in escaped plain
multiline dual-family mixed-length case-variant-with-digit raw literal)Tag1LengthMix"_tag;

static constexpr auto DecoyFamilyBetaCaseLowerDigitShort = R"b2(\x74\x61\x67 marker in escaped plain
multiline dual-family mixed-length case-variant-with-digit raw literal)b2"_tag;
static constexpr auto DecoyFamilyBetaCaseUpperDigitMedium = R"BETA2(\x74\x61\x67 marker in escaped plain
multiline dual-family mixed-length case-variant-with-digit raw literal)BETA2"_tag;
static constexpr auto DecoyFamilyBetaCaseMixedDigitLong = R"Be2LongerMix(\u0074\u0061\u0067 marker in escaped plain
multiline dual-family mixed-length case-variant-with-digit raw literal)Be2LongerMix"_tag;
using GoodAlias = int;
