#pragma once

static constexpr auto DecoyUtf16Raw = uR"pf(bad_alias marker in uR raw literal)pf";
static constexpr auto DecoyUtf32Raw = UR"pf(bad_alias marker in UR raw literal)pf";
using GoodAlias = int;
