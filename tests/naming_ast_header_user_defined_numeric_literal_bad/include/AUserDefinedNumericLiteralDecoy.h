#pragma once

constexpr long double operator"" _km(long double value) {
  return value;
}

constexpr unsigned long long operator"" _id(unsigned long long value) {
  return value;
}

static constexpr auto DecoyDistance = 12.0_km;
static constexpr auto DecoyIdentifier = 42_id;
using GoodAlias = int;
