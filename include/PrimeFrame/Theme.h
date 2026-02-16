#pragma once

#include "PrimeFrame/Types.h"

#include <optional>
#include <string>
#include <vector>

namespace PrimeFrame {

struct Color {
  float r = 0.0f;
  float g = 0.0f;
  float b = 0.0f;
  float a = 1.0f;
};

struct RectStyle {
  ColorToken fill = 0;
  float opacity = 1.0f;
};

struct TextStyle {
  FontId font = 0;
  float size = 14.0f;
  float weight = 400.0f;
  float slant = 0.0f;
  float lineHeight = 0.0f;
  float tracking = 0.0f;
  ColorToken color = 0;
};

struct RectStyleOverride {
  std::optional<Color> fill;
  std::optional<float> opacity;
};

struct TextStyleOverride {
  std::optional<float> size;
  std::optional<float> weight;
  std::optional<float> slant;
  std::optional<float> lineHeight;
  std::optional<float> tracking;
  std::optional<Color> color;
};

struct Theme {
  std::string name;
  std::vector<Color> palette;
  std::vector<RectStyle> rectStyles;
  std::vector<TextStyle> textStyles;
};

struct ResolvedRectStyle {
  Color fill;
  float opacity = 1.0f;
};

struct ResolvedTextStyle {
  FontId font = 0;
  float size = 14.0f;
  float weight = 400.0f;
  float slant = 0.0f;
  float lineHeight = 0.0f;
  float tracking = 0.0f;
  Color color;
};

ResolvedRectStyle resolveRectStyle(Theme const& theme, RectStyleToken token,
                                  RectStyleOverride const& overrideStyle);
ResolvedTextStyle resolveTextStyle(Theme const& theme, TextStyleToken token,
                                   TextStyleOverride const& overrideStyle);

} // namespace PrimeFrame
