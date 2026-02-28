#pragma once

#include <cstddef>

constexpr std::size_t operator"" _tag(const char* text, std::size_t size) {
  (void)text;
  return size;
}

static constexpr auto DecoyEscapedRawTaggedCaseLower = R"tagmix(\x74\x61\x67 marker in escaped plain
multiline case-variant raw literal)tagmix"_tag;
static constexpr auto DecoyEscapedRawTaggedCaseUpper = R"TAGMIX(\x74\x61\x67 marker in escaped plain
multiline case-variant raw literal)TAGMIX"_tag;
static constexpr auto DecoyEscapedRawTaggedCaseMixed = R"TagMix(\u0074\u0061\u0067 marker in escaped plain
multiline case-variant raw literal)TagMix"_tag;
using GoodAlias = int;
