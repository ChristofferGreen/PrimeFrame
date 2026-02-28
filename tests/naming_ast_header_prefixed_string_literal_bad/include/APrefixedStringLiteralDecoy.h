#pragma once

static constexpr auto DecoyU8 = u8"bad_alias marker in u8 literal";
static constexpr auto DecoyWide = L"bad_alias marker in L literal";
using GoodAlias = int;
