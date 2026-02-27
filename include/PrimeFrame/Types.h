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

enum class DirtyFlags : uint8_t {
  None = 0,
  Structure = 1u << 0u,
  Layout = 1u << 1u,
  Visual = 1u << 2u,
  Input = 1u << 3u,
  All = 0x0Fu
};

constexpr DirtyFlags operator|(DirtyFlags lhs, DirtyFlags rhs) {
  return static_cast<DirtyFlags>(static_cast<uint8_t>(lhs) | static_cast<uint8_t>(rhs));
}

constexpr DirtyFlags operator&(DirtyFlags lhs, DirtyFlags rhs) {
  return static_cast<DirtyFlags>(static_cast<uint8_t>(lhs) & static_cast<uint8_t>(rhs));
}

constexpr DirtyFlags operator~(DirtyFlags value) {
  return static_cast<DirtyFlags>(~static_cast<uint8_t>(value));
}

inline DirtyFlags& operator|=(DirtyFlags& lhs, DirtyFlags rhs) {
  lhs = lhs | rhs;
  return lhs;
}

inline DirtyFlags& operator&=(DirtyFlags& lhs, DirtyFlags rhs) {
  lhs = lhs & rhs;
  return lhs;
}

constexpr bool anyDirty(DirtyFlags value, DirtyFlags mask = DirtyFlags::All) {
  return static_cast<uint8_t>(value & mask) != 0u;
}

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
