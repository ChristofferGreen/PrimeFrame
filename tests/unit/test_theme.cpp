#include "PrimeFrame/Theme.h"
#include "test_harness.hpp"

#include <cmath>

using namespace PrimeFrame;

PM_TEST(Theme, ResolveRectStyle) {
  Theme theme;
  theme.palette.push_back(Color{0.1f, 0.2f, 0.3f, 1.0f});
  theme.palette.push_back(Color{0.9f, 0.8f, 0.7f, 0.5f});
  theme.rectStyles.push_back(RectStyle{1, 0.6f});

  RectStyleOverride overrideStyle;
  overrideStyle.opacity = 0.8f;

  ResolvedRectStyle resolved = resolveRectStyle(theme, 0, overrideStyle);
  PM_CHECK(std::abs(resolved.opacity - 0.8f) < 0.001f, "rect opacity override");
  PM_CHECK(std::abs(resolved.fill.r - 0.9f) < 0.001f, "rect color from palette");

  RectStyleOverride overrideFill;
  overrideFill.fill = Color{0.5f, 0.5f, 0.5f, 1.0f};
  ResolvedRectStyle resolved2 = resolveRectStyle(theme, 99, overrideFill);
  PM_CHECK(std::abs(resolved2.fill.r - 0.5f) < 0.001f, "rect override fill");
}

PM_TEST(Theme, ResolveTextStyle) {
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
  PM_CHECK(std::abs(resolved.size - 22.0f) < 0.001f, "text size override");
  PM_CHECK(std::abs(resolved.weight - 600.0f) < 0.001f, "text weight from theme");
  PM_CHECK(std::abs(resolved.color.g - 0.3f) < 0.001f, "text color from palette");
}
