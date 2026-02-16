#include "PrimeFrame/Events.h"

#include <algorithm>
#include <cmath>

namespace PrimeFrame {

static bool point_in_layout(LayoutOut const& out, float x, float y) {
  if (!out.visible || out.absW <= 0.0f || out.absH <= 0.0f) {
    return false;
  }
  float x1 = out.absX + out.absW;
  float y1 = out.absY + out.absH;
  if (x < out.absX || x >= x1 || y < out.absY || y >= y1) {
    return false;
  }
  if (out.clipEnabled) {
    if (x < out.clipX0 || x >= out.clipX1 || y < out.clipY0 || y >= out.clipY1) {
      return false;
    }
  }
  return true;
}

NodeId EventRouter::rootForNode(Frame const& frame, NodeId node) const {
  NodeId cursor = node;
  Node const* current = frame.getNode(cursor);
  while (current && current->parent.isValid()) {
    cursor = current->parent;
    current = frame.getNode(cursor);
  }
  return cursor;
}

NodeId EventRouter::hitTest(Frame const& frame, LayoutOutput const& layout, float x, float y) const {
  NodeId best{};
  uint32_t bestOrder = 0;

  for (NodeId root : frame.roots()) {
    Node const* rootNode = frame.getNode(root);
    LayoutOut const* rootOut = layout.get(root);
    if (!rootNode || !rootOut) {
      continue;
    }
    if (!point_in_layout(*rootOut, x, y)) {
      continue;
    }

    std::vector<NodeId> stack;
    stack.push_back(root);
    while (!stack.empty()) {
      NodeId current = stack.back();
      stack.pop_back();
      LayoutOut const* out = layout.get(current);
      if (!out || !point_in_layout(*out, x, y)) {
        continue;
      }
      if (!best.isValid() || out->localOrder >= bestOrder) {
        best = current;
        bestOrder = out->localOrder;
      }

      Node const* node = frame.getNode(current);
      if (!node) {
        continue;
      }
      for (auto it = node->children.rbegin(); it != node->children.rend(); ++it) {
        if (it->isValid()) {
          stack.push_back(*it);
        }
      }
    }
  }

  return best;
}

NodeId EventRouter::hitTestViewport(Frame const& frame, LayoutOutput const& layout, float x, float y) const {
  NodeId best{};
  uint32_t bestOrder = 0;

  for (NodeId root : frame.roots()) {
    LayoutOut const* rootOut = layout.get(root);
    if (!rootOut || !point_in_layout(*rootOut, x, y)) {
      continue;
    }

    std::vector<NodeId> stack;
    stack.push_back(root);
    while (!stack.empty()) {
      NodeId current = stack.back();
      stack.pop_back();
      LayoutOut const* out = layout.get(current);
      Node const* node = frame.getNode(current);
      if (!out || !node) {
        continue;
      }
      if (!point_in_layout(*out, x, y)) {
        continue;
      }
      if (node->isViewport) {
        if (!best.isValid() || out->localOrder >= bestOrder) {
          best = current;
          bestOrder = out->localOrder;
        }
      }
      for (auto it = node->children.rbegin(); it != node->children.rend(); ++it) {
        if (it->isValid()) {
          stack.push_back(*it);
        }
      }
    }
  }

  return best;
}

bool EventRouter::dispatchToNode(Event const& event, Frame& frame, NodeId node) const {
  Node const* n = frame.getNode(node);
  if (!n) {
    return false;
  }
  if (n->callbacks == InvalidCallbackId) {
    return false;
  }
  Callback const* cb = frame.getCallback(n->callbacks);
  if (!cb || !cb->onEvent) {
    return false;
  }
  return cb->onEvent(event);
}

bool EventRouter::dispatch(Event const& event, Frame& frame, LayoutOutput const& layout, FocusManager* focus) {
  if (event.type == EventType::KeyDown || event.type == EventType::KeyUp || event.type == EventType::TextInput) {
    if (!focus) {
      return false;
    }
    NodeId focused = focus->focusedNode();
    if (!focused.isValid()) {
      return false;
    }
    return dispatchToNode(event, frame, focused);
  }

  if (event.type == EventType::PointerScroll) {
    NodeId target = hitTestViewport(frame, layout, event.x, event.y);
    if (!target.isValid()) {
      target = hitTest(frame, layout, event.x, event.y);
    }
    while (target.isValid()) {
      if (dispatchToNode(event, frame, target)) {
        return true;
      }
      Node const* node = frame.getNode(target);
      if (!node) {
        break;
      }
      target = node->parent;
    }
    return false;
  }

  auto captureIt = captures_.find(event.pointerId);
  if (captureIt != captures_.end()) {
    CaptureState& state = captureIt->second;
    Event routed = event;
    if (event.type == EventType::PointerMove) {
      float dx = event.x - state.startX;
      float dy = event.y - state.startY;
      float dist = std::sqrt(dx * dx + dy * dy);
      if (!state.dragging && dist >= dragThresholdPx_) {
        state.dragging = true;
      }
      if (state.dragging) {
        routed.type = EventType::PointerDrag;
      }
    }
    bool accepted = dispatchToNode(routed, frame, state.node);
    if (event.type == EventType::PointerUp || event.type == EventType::PointerCancel) {
      captures_.erase(captureIt);
    }
    return accepted;
  }

  if (event.type == EventType::PointerDown) {
    NodeId hit = hitTest(frame, layout, event.x, event.y);
    if (!hit.isValid()) {
      return false;
    }
    if (focus) {
      NodeId root = rootForNode(frame, hit);
      if (root.isValid()) {
        focus->setActiveRoot(frame, layout, root);
      }
    }
    NodeId target = hit;
    while (target.isValid()) {
      if (dispatchToNode(event, frame, target)) {
        captures_[event.pointerId] = CaptureState{target, event.x, event.y, false};
        return true;
      }
      Node const* node = frame.getNode(target);
      if (!node) {
        break;
      }
      target = node->parent;
    }
    return false;
  }

  if (event.type == EventType::PointerMove || event.type == EventType::PointerDrag || event.type == EventType::PointerUp || event.type == EventType::PointerCancel) {
    NodeId target = hitTest(frame, layout, event.x, event.y);
    while (target.isValid()) {
      if (dispatchToNode(event, frame, target)) {
        return true;
      }
      Node const* node = frame.getNode(target);
      if (!node) {
        break;
      }
      target = node->parent;
    }
    return false;
  }

  return false;
}

void EventRouter::clearCapture(int pointerId) {
  captures_.erase(pointerId);
}

void EventRouter::clearAllCaptures() {
  captures_.clear();
}

NodeId EventRouter::capturedNode(int pointerId) const {
  auto it = captures_.find(pointerId);
  if (it == captures_.end()) {
    return NodeId{};
  }
  return it->second.node;
}

} // namespace PrimeFrame
