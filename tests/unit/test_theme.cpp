#include "PrimeFrame/Theme.h"

#include "third_party/doctest.h"

#include <cmath>

using namespace PrimeFrame;

TEST_SUITE_BEGIN("primeframe.theme");

TEST_CASE("resolve rect style") {
  Theme theme;
  theme.palette.push_back(Color{0.1f, 0.2f, 0.3f, 1.0f});
  theme.palette.push_back(Color{0.9f, 0.8f, 0.7f, 0.5f});
  theme.rectStyles.push_back(RectStyle{1, 0.6f});

  RectStyleOverride overrideStyle;
  overrideStyle.opacity = 0.8f;

  ResolvedRectStyle resolved = resolveRectStyle(theme, 0, overrideStyle);
  CHECK(std::abs(resolved.opacity - 0.8f) < 0.001f);
  CHECK(std::abs(resolved.fill.r - 0.9f) < 0.001f);

  RectStyleOverride overrideFill;
  overrideFill.fill = Color{0.5f, 0.5f, 0.5f, 1.0f};
  ResolvedRectStyle resolved2 = resolveRectStyle(theme, 99, overrideFill);
  CHECK(std::abs(resolved2.fill.r - 0.5f) < 0.001f);
}

TEST_CASE("resolve rect style clamps opacity override") {
  Theme theme;
  theme.palette.push_back(Color{0.2f, 0.2f, 0.2f, 1.0f});
  theme.rectStyles.push_back(RectStyle{0, 0.4f});

  RectStyleOverride high;
  high.opacity = 2.0f;
  ResolvedRectStyle resolvedHigh = resolveRectStyle(theme, 0, high);
  CHECK(std::abs(resolvedHigh.opacity - 1.0f) < 0.001f);

  RectStyleOverride low;
  low.opacity = -1.0f;
  ResolvedRectStyle resolvedLow = resolveRectStyle(theme, 0, low);
  CHECK(std::abs(resolvedLow.opacity - 0.0f) < 0.001f);
}

TEST_CASE("resolve text style") {
  Theme theme;
  theme.palette.push_back(Color{0.2f, 0.3f, 0.4f, 1.0f});
  TextStyle base;
  base.size = 18.0f;
  base.weight = 600.0f;
  base.color = 0;
  theme.textStyles.push_back(base);

  TextStyleOverride overrideStyle;
  overrideStyle.size = 22.0f;

  ResolvedTextStyle resolved = resolveTextStyle(theme, 0, overrideStyle);
  CHECK(std::abs(resolved.size - 22.0f) < 0.001f);
  CHECK(std::abs(resolved.weight - 600.0f) < 0.001f);
  CHECK(std::abs(resolved.color.g - 0.3f) < 0.001f);
}

TEST_SUITE_END();
