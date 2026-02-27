#include "PrimeFrame/Events.h"

#include <algorithm>
#include <cmath>

namespace PrimeFrame {

static bool point_in_layout(LayoutOut const& out, float x, float y) {
  if (!out.visible || out.absW <= 0.0f || out.absH <= 0.0f) {
    return false;
  }
  RoundedRect bounds = roundRect(out.absX, out.absY, out.absW, out.absH);
  if (bounds.x0 >= bounds.x1 || bounds.y0 >= bounds.y1) {
    return false;
  }
  if (x < static_cast<float>(bounds.x0) || x >= static_cast<float>(bounds.x1) ||
      y < static_cast<float>(bounds.y0) || y >= static_cast<float>(bounds.y1)) {
    return false;
  }
  if (out.clipEnabled) {
    RoundedRect clip = roundRect(out.clipX0, out.clipY0, out.clipX1, out.clipY1, true);
    if (clip.x0 >= clip.x1 || clip.y0 >= clip.y1) {
      return false;
    }
    if (x < static_cast<float>(clip.x0) || x >= static_cast<float>(clip.x1) ||
        y < static_cast<float>(clip.y0) || y >= static_cast<float>(clip.y1)) {
      return false;
    }
  }
  return true;
}

static Event route_event(Event const& base, LayoutOutput const& layout, NodeId target) {
  Event routed = base;
  routed.target = target;
  LayoutOut const* out = layout.get(target);
  if (out) {
    routed.localX = base.x - out->absX;
    routed.localY = base.y - out->absY;
    routed.targetW = out->absW;
    routed.targetH = out->absH;
  }
  return routed;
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
  uint32_t hitTestCost = 0;

  auto contains = [&](LayoutOut const& out) {
    hitTestCost++;
    return point_in_layout(out, x, y);
  };

  for (NodeId root : frame.roots()) {
    Node const* rootNode = frame.getNode(root);
    LayoutOut const* rootOut = layout.get(root);
    if (!rootNode || !rootOut) {
      continue;
    }
    if (!contains(*rootOut)) {
      continue;
    }

    std::vector<NodeId> stack;
    stack.push_back(root);
    while (!stack.empty()) {
      NodeId current = stack.back();
      stack.pop_back();
      LayoutOut const* out = layout.get(current);
      if (!out || !contains(*out)) {
        continue;
      }
      Node const* node = frame.getNode(current);
      if (!node) {
        continue;
      }
      if (node->hitTestVisible) {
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

  recordHitTestCost(hitTestCost);
  return best;
}

NodeId EventRouter::hitTestViewport(Frame const& frame, LayoutOutput const& layout, float x, float y) const {
  NodeId best{};
  uint32_t bestOrder = 0;
  uint32_t hitTestCost = 0;

  auto contains = [&](LayoutOut const& out) {
    hitTestCost++;
    return point_in_layout(out, x, y);
  };

  for (NodeId root : frame.roots()) {
    LayoutOut const* rootOut = layout.get(root);
    if (!rootOut || !contains(*rootOut)) {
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
      if (!contains(*out)) {
        continue;
      }
      if (node->isViewport && node->hitTestVisible) {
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

  recordHitTestCost(hitTestCost);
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
  if (event.type == EventType::KeyDown && focus) {
    constexpr int KeyTab = 0x2B;
    constexpr uint32_t ShiftMask = 1u << 0u;
    if (event.key == KeyTab) {
      bool forward = (event.modifiers & ShiftMask) == 0u;
      if (focus->handleTab(frame, layout, forward)) {
        return true;
      }
    }
  }
  if (event.type == EventType::KeyDown || event.type == EventType::KeyUp || event.type == EventType::TextInput) {
    if (!focus) {
      return false;
    }
    NodeId focused = focus->focusedNode();
    if (!focused.isValid()) {
      return false;
    }
    Event routed = route_event(event, layout, focused);
    return dispatchToNode(routed, frame, focused);
  }

  if (event.type == EventType::PointerScroll) {
    NodeId target = hitTestViewport(frame, layout, event.x, event.y);
    if (!target.isValid()) {
      target = hitTest(frame, layout, event.x, event.y);
    }
    while (target.isValid()) {
      Event routed = route_event(event, layout, target);
      if (dispatchToNode(routed, frame, target)) {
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
    routed = route_event(routed, layout, state.node);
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
    bool hoverHandled = false;
    auto hoverIt = hoverTargets_.find(event.pointerId);
    NodeId hovered = hoverIt != hoverTargets_.end() ? hoverIt->second : NodeId{};
    if (hit != hovered) {
      if (hovered.isValid()) {
        Event leaveEvent = event;
        leaveEvent.type = EventType::PointerLeave;
        Event routedLeave = route_event(leaveEvent, layout, hovered);
        hoverHandled = dispatchToNode(routedLeave, frame, hovered) || hoverHandled;
      }
      if (hit.isValid()) {
        Event enterEvent = event;
        enterEvent.type = EventType::PointerEnter;
        Event routedEnter = route_event(enterEvent, layout, hit);
        hoverHandled = dispatchToNode(routedEnter, frame, hit) || hoverHandled;
      }
      if (hit.isValid()) {
        hoverTargets_[event.pointerId] = hit;
      } else {
        hoverTargets_.erase(event.pointerId);
      }
    }
    if (focus) {
      NodeId root = rootForNode(frame, hit);
      if (root.isValid()) {
        focus->setActiveRoot(frame, layout, root);
      }
      NodeId focusTarget = hit;
      while (focusTarget.isValid()) {
        Node const* node = frame.getNode(focusTarget);
        if (!node) {
          break;
        }
        if (node->focusable) {
          focus->setFocus(frame, layout, focusTarget);
          break;
        }
        focusTarget = node->parent;
      }
    }
    NodeId target = hit;
    while (target.isValid()) {
      Event routed = route_event(event, layout, target);
      if (dispatchToNode(routed, frame, target)) {
        captures_[event.pointerId] = CaptureState{target, event.x, event.y, false};
        return true;
      }
      Node const* node = frame.getNode(target);
      if (!node) {
        break;
      }
      target = node->parent;
    }
    return hoverHandled;
  }

  if (event.type == EventType::PointerMove || event.type == EventType::PointerDrag || event.type == EventType::PointerUp || event.type == EventType::PointerCancel) {
    NodeId target = hitTest(frame, layout, event.x, event.y);
    bool hoverHandled = false;
    if (event.type == EventType::PointerMove) {
      auto hoverIt = hoverTargets_.find(event.pointerId);
      NodeId hovered = hoverIt != hoverTargets_.end() ? hoverIt->second : NodeId{};
      if (target != hovered) {
        if (hovered.isValid()) {
          Event leaveEvent = event;
          leaveEvent.type = EventType::PointerLeave;
          Event routedLeave = route_event(leaveEvent, layout, hovered);
          hoverHandled = dispatchToNode(routedLeave, frame, hovered) || hoverHandled;
        }
        if (target.isValid()) {
          Event enterEvent = event;
          enterEvent.type = EventType::PointerEnter;
          Event routedEnter = route_event(enterEvent, layout, target);
          hoverHandled = dispatchToNode(routedEnter, frame, target) || hoverHandled;
        }
        if (target.isValid()) {
          hoverTargets_[event.pointerId] = target;
        } else {
          hoverTargets_.erase(event.pointerId);
        }
      }
    }
    while (target.isValid()) {
      Event routed = route_event(event, layout, target);
      if (dispatchToNode(routed, frame, target)) {
        return true;
      }
      Node const* node = frame.getNode(target);
      if (!node) {
        break;
      }
      target = node->parent;
    }
    return hoverHandled;
  }

  return false;
}

void EventRouter::clearCapture(int pointerId) {
  captures_.erase(pointerId);
  hoverTargets_.erase(pointerId);
}

void EventRouter::clearAllCaptures() {
  captures_.clear();
  hoverTargets_.clear();
}

NodeId EventRouter::capturedNode(int pointerId) const {
  auto it = captures_.find(pointerId);
  if (it == captures_.end()) {
    return NodeId{};
  }
  return it->second.node;
}

bool EventRouter::hasCaptures() const {
  return !captures_.empty();
}

EventDiagnostics EventRouter::diagnostics() const {
  return diagnostics_;
}

void EventRouter::resetDiagnostics() {
  diagnostics_ = {};
}

void EventRouter::recordHitTestCost(uint32_t cost) const {
  diagnostics_.hitTestQueries++;
  diagnostics_.hitTestCost += cost;
  diagnostics_.lastHitTestCost = cost;
}

} // namespace PrimeFrame
