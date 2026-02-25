#pragma once

#include "PrimeFrame/Focus.h"
#include "PrimeFrame/Layout.h"

#include <string>
#include <unordered_map>
#include <vector>

namespace PrimeFrame {

enum class EventType : uint8_t {
  PointerDown,
  PointerMove,
  PointerUp,
  PointerCancel,
  PointerEnter,
  PointerLeave,
  PointerScroll,
  PointerDrag,
  KeyDown,
  KeyUp,
  TextInput
};

struct Event {
  EventType type = EventType::PointerMove;
  int pointerId = 0;
  float x = 0.0f;
  float y = 0.0f;
  float scrollX = 0.0f;
  float scrollY = 0.0f;
  NodeId target{};
  float localX = 0.0f;
  float localY = 0.0f;
  float targetW = 0.0f;
  float targetH = 0.0f;
  int key = 0;
  uint32_t modifiers = 0;
  std::string text;
};

class EventRouter {
public:
  bool dispatch(Event const& event, Frame& frame, LayoutOutput const& layout, FocusManager* focus = nullptr);
  void clearCapture(int pointerId);
  void clearAllCaptures();
  NodeId capturedNode(int pointerId) const;
  bool hasCaptures() const;

  void setDragThreshold(float thresholdPx) { dragThresholdPx_ = thresholdPx; }

private:
  struct CaptureState {
    NodeId node{};
    float startX = 0.0f;
    float startY = 0.0f;
    bool dragging = false;
  };

  bool dispatchToNode(Event const& event, Frame& frame, NodeId node) const;
  NodeId hitTest(Frame const& frame, LayoutOutput const& layout, float x, float y) const;
  NodeId hitTestViewport(Frame const& frame, LayoutOutput const& layout, float x, float y) const;
  NodeId rootForNode(Frame const& frame, NodeId node) const;

  std::unordered_map<int, CaptureState> captures_;
  std::unordered_map<int, NodeId> hoverTargets_;
  float dragThresholdPx_ = 4.0f;
};

} // namespace PrimeFrame
