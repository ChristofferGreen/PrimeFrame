#pragma once

static constexpr auto DecoyU8Raw = u8R"pf(bad_alias marker in u8R raw literal)pf";
static constexpr auto DecoyWideRaw = LR"pf(bad_alias marker in LR raw literal)pf";
using GoodAlias = int;
