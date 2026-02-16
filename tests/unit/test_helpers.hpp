#pragma once

#include "PrimeFrame/Frame.h"
#include "PrimeFrame/Layout.h"
#include "PrimeFrame/Theme.h"

namespace PrimeFrameTestHelpers {

inline PrimeFrame::NodeId makeNode(PrimeFrame::Frame& frame, float width, float height) {
  PrimeFrame::NodeId id = frame.createNode();
  PrimeFrame::Node* node = frame.getNode(id);
  node->sizeHint.width.preferred = width;
  node->sizeHint.height.preferred = height;
  return id;
}

inline PrimeFrame::NodeId makeRoot(PrimeFrame::Frame& frame, float width, float height) {
  PrimeFrame::NodeId id = makeNode(frame, width, height);
  frame.addRoot(id);
  return id;
}

inline void setSizeHint(PrimeFrame::Node& node, float width, float height) {
  node.sizeHint.width.preferred = width;
  node.sizeHint.height.preferred = height;
}

inline PrimeFrame::ThemeId addTestTheme(PrimeFrame::Frame& frame, float textSize) {
  PrimeFrame::Theme theme;
  theme.name = "Test";
  theme.palette.push_back(PrimeFrame::Color{0.1f, 0.2f, 0.3f, 1.0f});
  PrimeFrame::TextStyle textStyle;
  textStyle.size = textSize;
  theme.textStyles.push_back(textStyle);
  theme.rectStyles.push_back(PrimeFrame::RectStyle{0, 1.0f});
  return frame.addTheme(theme);
}

} // namespace PrimeFrameTestHelpers
