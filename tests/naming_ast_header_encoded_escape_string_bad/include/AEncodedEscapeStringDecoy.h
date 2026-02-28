#pragma once

static constexpr char DecoyUniversal[] =
    "\u0062\u0061\u0064\u005falias marker in universal-character-name literal";
static constexpr char DecoyHex[] =
    "\x62\x61\x64\x5f" "alias marker in hex-escape literal";
using GoodAlias = int;
