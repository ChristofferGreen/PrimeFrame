#pragma once

#include <cstdint>
#include <limits>
#include <optional>

namespace PrimeFrame {

constexpr uint32_t InvalidIndex = std::numeric_limits<uint32_t>::max();

struct NodeId {
  uint32_t index = InvalidIndex;
  uint32_t generation = 0;

  constexpr bool isValid() const {
    return index != InvalidIndex;
  }

  friend constexpr bool operator==(NodeId lhs, NodeId rhs) {
    return lhs.index == rhs.index && lhs.generation == rhs.generation;
  }

  friend constexpr bool operator!=(NodeId lhs, NodeId rhs) {
    return !(lhs == rhs);
  }
};

using PrimitiveId = uint32_t;
using CallbackId = uint32_t;
using ThemeId = uint32_t;
using ImageId = uint32_t;
using FontId = uint32_t;
using ColorToken = uint16_t;
using RectStyleToken = uint16_t;
using TextStyleToken = uint16_t;

constexpr CallbackId InvalidCallbackId = 0;
constexpr ThemeId DefaultThemeId = 0;

enum class LayoutType : uint8_t {
  None,
  VerticalStack,
  HorizontalStack,
  Overlay
};

struct Insets {
  float left = 0.0f;
  float top = 0.0f;
  float right = 0.0f;
  float bottom = 0.0f;

  constexpr float horizontal() const { return left + right; }
  constexpr float vertical() const { return top + bottom; }
};

struct SizeAxis {
  std::optional<float> min;
  std::optional<float> max;
  std::optional<float> preferred;
  float stretch = 0.0f;
};

struct SizeHint {
  SizeAxis width;
  SizeAxis height;
};

} // namespace PrimeFrame
