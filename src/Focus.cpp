#include "PrimeFrame/Focus.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace PrimeFrame {

static bool rect_intersects_clip(LayoutOut const& out) {
  if (out.absW <= 0.0f || out.absH <= 0.0f) {
    return false;
  }
  float x0 = out.absX;
  float y0 = out.absY;
  float x1 = out.absX + out.absW;
  float y1 = out.absY + out.absH;
  if (out.clipEnabled) {
    float cx0 = out.clipX0;
    float cy0 = out.clipY0;
    float cx1 = out.clipX1;
    float cy1 = out.clipY1;
    if (x1 <= cx0 || x0 >= cx1 || y1 <= cy0 || y0 >= cy1) {
      return false;
    }
  }
  return true;
}

bool FocusManager::isFocusable(Frame const& frame, LayoutOutput const& layout, NodeId node) const {
  Node const* n = frame.getNode(node);
  LayoutOut const* out = layout.get(node);
  if (!n || !out) {
    return false;
  }
  if (!n->focusable || !out->visible) {
    return false;
  }
  return rect_intersects_clip(*out);
}

void FocusManager::collectFocusable(Frame const& frame, LayoutOutput const& layout, NodeId root,
                                    std::vector<NodeId>& out) const {
  Node const* node = frame.getNode(root);
  if (!node) {
    return;
  }
  if (isFocusable(frame, layout, root)) {
    out.push_back(root);
  }
  for (NodeId child : node->children) {
    collectFocusable(frame, layout, child, out);
  }
}

static void invoke_focus(Frame const& frame, NodeId node, bool focus) {
  Node const* n = frame.getNode(node);
  if (!n) {
    return;
  }
  if (n->callbacks == InvalidCallbackId) {
    return;
  }
  Callback const* cb = frame.getCallback(n->callbacks);
  if (!cb) {
    return;
  }
  if (focus) {
    if (cb->onFocus) {
      cb->onFocus();
    }
  } else {
    if (cb->onBlur) {
      cb->onBlur();
    }
  }
}

bool FocusManager::setFocus(Frame const& frame, LayoutOutput const& layout, NodeId node) {
  if (node == focusedNode_) {
    return false;
  }
  if (!node.isValid()) {
    return clearFocus(frame);
  }
  if (!isFocusable(frame, layout, node)) {
    return false;
  }
  if (focusedNode_.isValid()) {
    invoke_focus(frame, focusedNode_, false);
  }
  focusedNode_ = node;
  invoke_focus(frame, focusedNode_, true);
  return true;
}

bool FocusManager::clearFocus(Frame const& frame) {
  if (!focusedNode_.isValid()) {
    return false;
  }
  invoke_focus(frame, focusedNode_, false);
  focusedNode_ = NodeId{};
  return true;
}

bool FocusManager::focusFirstInRoot(Frame const& frame, LayoutOutput const& layout, NodeId root) {
  std::vector<NodeId> focusables;
  collectFocusable(frame, layout, root, focusables);
  if (focusables.empty()) {
    return clearFocus(frame);
  }

  bool hasTabIndex = false;
  for (NodeId id : focusables) {
    Node const* node = frame.getNode(id);
    if (node && node->tabIndex >= 0) {
      hasTabIndex = true;
      break;
    }
  }

  if (hasTabIndex) {
    std::sort(focusables.begin(), focusables.end(), [&](NodeId a, NodeId b) {
      Node const* nodeA = frame.getNode(a);
      Node const* nodeB = frame.getNode(b);
      int32_t tabA = nodeA ? nodeA->tabIndex : std::numeric_limits<int32_t>::max();
      int32_t tabB = nodeB ? nodeB->tabIndex : std::numeric_limits<int32_t>::max();
      if (tabA != tabB) {
        return tabA < tabB;
      }
      LayoutOut const* outA = layout.get(a);
      LayoutOut const* outB = layout.get(b);
      uint32_t orderA = outA ? outA->localOrder : 0;
      uint32_t orderB = outB ? outB->localOrder : 0;
      return orderA < orderB;
    });
  } else {
    std::sort(focusables.begin(), focusables.end(), [&](NodeId a, NodeId b) {
      LayoutOut const* outA = layout.get(a);
      LayoutOut const* outB = layout.get(b);
      float ay = outA ? outA->absY : 0.0f;
      float by = outB ? outB->absY : 0.0f;
      if (ay != by) {
        return ay < by;
      }
      float ax = outA ? outA->absX : 0.0f;
      float bx = outB ? outB->absX : 0.0f;
      if (ax != bx) {
        return ax < bx;
      }
      uint32_t orderA = outA ? outA->localOrder : 0;
      uint32_t orderB = outB ? outB->localOrder : 0;
      return orderA < orderB;
    });
  }

  return setFocus(frame, layout, focusables.front());
}

bool FocusManager::handleTab(Frame const& frame, LayoutOutput const& layout, bool forward) {
  if (!activeRoot_.isValid()) {
    if (frame.roots().empty()) {
      return false;
    }
    activeRoot_ = frame.roots().back();
  }

  std::vector<NodeId> focusables;
  collectFocusable(frame, layout, activeRoot_, focusables);
  if (focusables.empty()) {
    return clearFocus(frame);
  }

  bool hasTabIndex = false;
  for (NodeId id : focusables) {
    Node const* node = frame.getNode(id);
    if (node && node->tabIndex >= 0) {
      hasTabIndex = true;
      break;
    }
  }

  if (hasTabIndex) {
    std::sort(focusables.begin(), focusables.end(), [&](NodeId a, NodeId b) {
      Node const* nodeA = frame.getNode(a);
      Node const* nodeB = frame.getNode(b);
      int32_t tabA = nodeA ? nodeA->tabIndex : std::numeric_limits<int32_t>::max();
      int32_t tabB = nodeB ? nodeB->tabIndex : std::numeric_limits<int32_t>::max();
      if (tabA != tabB) {
        return tabA < tabB;
      }
      LayoutOut const* outA = layout.get(a);
      LayoutOut const* outB = layout.get(b);
      uint32_t orderA = outA ? outA->localOrder : 0;
      uint32_t orderB = outB ? outB->localOrder : 0;
      return orderA < orderB;
    });
  } else {
    std::sort(focusables.begin(), focusables.end(), [&](NodeId a, NodeId b) {
      LayoutOut const* outA = layout.get(a);
      LayoutOut const* outB = layout.get(b);
      float ay = outA ? outA->absY : 0.0f;
      float by = outB ? outB->absY : 0.0f;
      if (ay != by) {
        return ay < by;
      }
      float ax = outA ? outA->absX : 0.0f;
      float bx = outB ? outB->absX : 0.0f;
      if (ax != bx) {
        return ax < bx;
      }
      uint32_t orderA = outA ? outA->localOrder : 0;
      uint32_t orderB = outB ? outB->localOrder : 0;
      return orderA < orderB;
    });
  }

  auto it = std::find(focusables.begin(), focusables.end(), focusedNode_);
  if (it == focusables.end()) {
    size_t startIndex = forward ? 0 : focusables.size() - 1;
    return setFocus(frame, layout, focusables[startIndex]);
  }

  size_t index = static_cast<size_t>(std::distance(focusables.begin(), it));
  if (forward) {
    index = (index + 1) % focusables.size();
  } else {
    index = (index == 0) ? focusables.size() - 1 : index - 1;
  }

  return setFocus(frame, layout, focusables[index]);
}

bool FocusManager::updateAfterRebuild(Frame const& frame, LayoutOutput const& layout) {
  if (focusedNode_.isValid()) {
    if (!isFocusable(frame, layout, focusedNode_)) {
      clearFocus(frame);
    }
  }
  if (activeRoot_.isValid()) {
    Node const* node = frame.getNode(activeRoot_);
    if (!node) {
      activeRoot_ = NodeId{};
    }
  }
  return true;
}

bool FocusManager::setActiveRoot(Frame& frame, LayoutOutput const& layout, NodeId root) {
  if (!root.isValid()) {
    return false;
  }
  activeRoot_ = root;
  frame.moveRootToFront(root);
  return focusFirstInRoot(frame, layout, root);
}

} // namespace PrimeFrame
