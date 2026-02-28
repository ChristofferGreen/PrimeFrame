#pragma once

static constexpr auto DecoyByteEscaped =
    u8"\x62\x61\x64\x5f" u8"alias marker in u8 escaped literal";
static constexpr auto DecoyUtf16Escaped =
    u"\x62\x61\x64\x5f" u"alias marker in u escaped literal";
static constexpr auto DecoyUtf32Escaped =
    U"\x62\x61\x64\x5f" U"alias marker in U escaped literal";
using GoodAlias = int;
