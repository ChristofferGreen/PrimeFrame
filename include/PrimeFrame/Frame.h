#pragma once

#include "PrimeFrame/Theme.h"
#include "PrimeFrame/Types.h"

#include <functional>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace PrimeFrame {

struct Event;

enum class PrimitiveType : uint8_t { Rect, Text, Image };

enum class WrapMode : uint8_t { None, Word, Character };

enum class TextAlign : uint8_t { Start, Center, End };

enum class ImageFit : uint8_t { Contain, Cover, Stretch };

struct TextBlock {
  std::string text;
  TextAlign align = TextAlign::Start;
  WrapMode wrap = WrapMode::Word;
  float maxWidth = 0.0f;
};

struct ImageStyle {
  ImageFit fit = ImageFit::Contain;
  ColorToken tint = 0;
  float opacity = 1.0f;
};

struct RectStyleRef {
  RectStyleToken token = 0;
  RectStyleOverride overrideStyle{};
};

struct TextStyleRef {
  TextStyleToken token = 0;
  TextStyleOverride overrideStyle{};
};

struct Primitive {
  PrimitiveType type = PrimitiveType::Rect;
  float offsetX = 0.0f;
  float offsetY = 0.0f;
  float width = 0.0f;
  float height = 0.0f;
  DirtyFlags dirtyFlags = DirtyFlags::All;

  RectStyleRef rect;
  TextBlock textBlock;
  TextStyleRef textStyle;
  ImageId image = 0;
  ImageStyle imageStyle;
};

struct Node {
  NodeId id{};
  NodeId parent{};
  std::vector<NodeId> children;
  DirtyFlags dirtyFlags = DirtyFlags::All;

  LayoutType layout = LayoutType::None;
  SizeHint sizeHint;
  Insets padding;
  float gap = 0.0f;

  bool visible = true;
  bool hitTestVisible = true;
  bool focusable = false;
  bool clipChildren = true;
  bool isViewport = false;
  int32_t tabIndex = -1;
  ThemeId theme = DefaultThemeId;
  CallbackId callbacks = InvalidCallbackId;

  float localX = 0.0f;
  float localY = 0.0f;
  float scrollX = 0.0f;
  float scrollY = 0.0f;

  std::vector<PrimitiveId> primitives;
};

struct Callback {
  std::function<bool(Event const&)> onEvent;
  std::function<void()> onFocus;
  std::function<void()> onBlur;
};

class Frame {
public:
  Frame();

  NodeId createNode();
  bool destroyNode(NodeId id);

  Node* getNode(NodeId id);
  Node const* getNode(NodeId id) const;

  bool addChild(NodeId parent, NodeId child);
  bool removeChild(NodeId parent, NodeId child);
  bool setParent(NodeId child, NodeId parent);

  void addRoot(NodeId node);
  bool removeRoot(NodeId node);
  bool moveRootToFront(NodeId node);

  PrimitiveId addPrimitive(Primitive primitive);
  Primitive* getPrimitive(PrimitiveId id);
  Primitive const* getPrimitive(PrimitiveId id) const;
  void markPrimitiveDirty(PrimitiveId id, DirtyFlags flags = DirtyFlags::All);
  void clearPrimitiveDirty(PrimitiveId id, DirtyFlags flags = DirtyFlags::All);
  DirtyFlags primitiveDirtyFlags(PrimitiveId id) const;

  CallbackId addCallback(Callback callback);
  Callback* getCallback(CallbackId id);
  Callback const* getCallback(CallbackId id) const;

  ThemeId addTheme(Theme theme);
  Theme* getTheme(ThemeId id);
  Theme const* getTheme(ThemeId id) const;

  std::span<NodeId const> roots() const { return roots_; }
  std::span<NodeId> roots() { return roots_; }

  std::span<Primitive const> primitives() const { return primitives_; }
  std::span<Callback const> callbacks() const { return callbacks_; }
  std::span<Theme const> themes() const { return themes_; }
  void markNodeDirty(NodeId id, DirtyFlags flags = DirtyFlags::All);
  void clearNodeDirty(NodeId id, DirtyFlags flags = DirtyFlags::All);
  DirtyFlags nodeDirtyFlags(NodeId id) const;

  size_t nodeCount() const { return nodes_.size(); }

private:
  struct NodeSlot {
    Node node;
    uint32_t generation = 0;
    bool alive = false;
  };

  NodeId allocateNode();
  bool isAlive(NodeId id) const;

  std::vector<NodeSlot> nodes_;
  std::vector<uint32_t> freeList_;
  std::vector<NodeId> roots_;
  std::vector<Primitive> primitives_;
  std::vector<Callback> callbacks_;
  std::vector<Theme> themes_;
};

} // namespace PrimeFrame
