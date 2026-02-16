#include "PrimeFrame/Theme.h"

#include <algorithm>

namespace PrimeFrame {

static Color resolveColor(Theme const& theme, ColorToken token) {
  if (theme.palette.empty()) {
    return Color{};
  }
  size_t index = static_cast<size_t>(token);
  if (index >= theme.palette.size()) {
    index = 0;
  }
  return theme.palette[index];
}

ResolvedRectStyle resolveRectStyle(Theme const& theme, RectStyleToken token,
                                  RectStyleOverride const& overrideStyle) {
  ResolvedRectStyle resolved;
  if (!theme.rectStyles.empty()) {
    size_t index = static_cast<size_t>(token);
    if (index >= theme.rectStyles.size()) {
      index = 0;
    }
    RectStyle const& base = theme.rectStyles[index];
    resolved.fill = resolveColor(theme, base.fill);
    resolved.opacity = base.opacity;
  } else {
    resolved.fill = resolveColor(theme, 0);
    resolved.opacity = 1.0f;
  }

  if (overrideStyle.fill.has_value()) {
    resolved.fill = *overrideStyle.fill;
  }
  if (overrideStyle.opacity.has_value()) {
    resolved.opacity = std::clamp(*overrideStyle.opacity, 0.0f, 1.0f);
  }
  return resolved;
}

ResolvedTextStyle resolveTextStyle(Theme const& theme, TextStyleToken token,
                                   TextStyleOverride const& overrideStyle) {
  ResolvedTextStyle resolved;
  if (!theme.textStyles.empty()) {
    size_t index = static_cast<size_t>(token);
    if (index >= theme.textStyles.size()) {
      index = 0;
    }
    TextStyle const& base = theme.textStyles[index];
    resolved.font = base.font;
    resolved.size = base.size;
    resolved.weight = base.weight;
    resolved.slant = base.slant;
    resolved.lineHeight = base.lineHeight;
    resolved.tracking = base.tracking;
    resolved.color = resolveColor(theme, base.color);
  } else {
    resolved.color = resolveColor(theme, 0);
  }

  if (overrideStyle.size.has_value()) {
    resolved.size = *overrideStyle.size;
  }
  if (overrideStyle.weight.has_value()) {
    resolved.weight = *overrideStyle.weight;
  }
  if (overrideStyle.slant.has_value()) {
    resolved.slant = *overrideStyle.slant;
  }
  if (overrideStyle.lineHeight.has_value()) {
    resolved.lineHeight = *overrideStyle.lineHeight;
  }
  if (overrideStyle.tracking.has_value()) {
    resolved.tracking = *overrideStyle.tracking;
  }
  if (overrideStyle.color.has_value()) {
    resolved.color = *overrideStyle.color;
  }
  return resolved;
}

} // namespace PrimeFrame
