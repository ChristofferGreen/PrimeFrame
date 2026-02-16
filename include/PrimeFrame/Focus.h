#pragma once

#include "PrimeFrame/Frame.h"
#include "PrimeFrame/Layout.h"

#include <vector>

namespace PrimeFrame {

class FocusManager {
public:
  NodeId focusedNode() const { return focusedNode_; }
  NodeId activeRoot() const { return activeRoot_; }

  bool setActiveRoot(Frame& frame, LayoutOutput const& layout, NodeId root);
  bool focusFirstInRoot(Frame const& frame, LayoutOutput const& layout, NodeId root);
  bool handleTab(Frame const& frame, LayoutOutput const& layout, bool forward);
  bool updateAfterRebuild(Frame const& frame, LayoutOutput const& layout);
  bool setFocus(Frame const& frame, LayoutOutput const& layout, NodeId node);
  bool clearFocus(Frame const& frame);

private:
  bool isFocusable(Frame const& frame, LayoutOutput const& layout, NodeId node) const;
  void collectFocusable(Frame const& frame, LayoutOutput const& layout, NodeId root,
                        std::vector<NodeId>& out) const;

  NodeId focusedNode_{};
  NodeId activeRoot_{};
};

} // namespace PrimeFrame
