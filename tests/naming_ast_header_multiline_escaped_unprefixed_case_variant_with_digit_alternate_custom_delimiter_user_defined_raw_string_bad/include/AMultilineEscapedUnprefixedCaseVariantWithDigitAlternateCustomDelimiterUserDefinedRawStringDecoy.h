#pragma once

#include <cstddef>

constexpr std::size_t operator"" _tag(const char* text, std::size_t size) {
  (void)text;
  return size;
}

static constexpr auto DecoyEscapedRawTaggedCaseLowerDigit = R"tag1mix(\x74\x61\x67 marker in escaped plain
multiline case-variant-with-digit raw literal)tag1mix"_tag;
static constexpr auto DecoyEscapedRawTaggedCaseUpperDigit = R"TAG1MIX(\x74\x61\x67 marker in escaped plain
multiline case-variant-with-digit raw literal)TAG1MIX"_tag;
static constexpr auto DecoyEscapedRawTaggedCaseMixedDigit = R"Tag1Mix(\u0074\u0061\u0067 marker in escaped plain
multiline case-variant-with-digit raw literal)Tag1Mix"_tag;
using GoodAlias = int;
