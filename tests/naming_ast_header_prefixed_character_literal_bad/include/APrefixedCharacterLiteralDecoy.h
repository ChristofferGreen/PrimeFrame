#pragma once

static constexpr char8_t DecoyUtf8 = u8'x';
static constexpr char16_t DecoyUtf16 = u'x';
static constexpr char32_t DecoyUtf32 = U'x';
static constexpr wchar_t DecoyWide = L'x';
static constexpr char16_t DecoyUtf16Escaped = u'\x78';
static constexpr char32_t DecoyUtf32Escaped = U'\u0078';
static constexpr wchar_t DecoyWideEscaped = L'\x78';
using GoodAlias = int;
