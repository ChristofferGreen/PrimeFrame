#pragma once

static constexpr char EscapedLiteral[] = "bad_" \
                                         "alias marker in escaped-line literal";
static constexpr char ConcatenatedLiteral[] = "bad_" "alias marker in concatenated literal";
using GoodAlias = int;
