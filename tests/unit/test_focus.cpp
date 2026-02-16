#include "PrimeFrame/Focus.h"
#include "PrimeFrame/Layout.h"
#include "test_harness.hpp"
#include "test_helpers.hpp"

using namespace PrimeFrame;
using PrimeFrameTestHelpers::makeNode;
using PrimeFrameTestHelpers::makeRoot;

PM_TEST(Focus, TabOrderSpatial) {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  Node* rootNode = frame.getNode(root);
  rootNode->layout = LayoutType::None;

  NodeId a = makeNode(frame, 10.0f, 10.0f);
  NodeId b = makeNode(frame, 10.0f, 10.0f);
  NodeId c = makeNode(frame, 10.0f, 10.0f);

  Node* nodeA = frame.getNode(a);
  Node* nodeB = frame.getNode(b);
  Node* nodeC = frame.getNode(c);

  nodeA->focusable = true;
  nodeB->focusable = true;
  nodeC->focusable = true;

  nodeA->localX = 0.0f;
  nodeA->localY = 0.0f;
  nodeB->localX = 20.0f;
  nodeB->localY = 0.0f;
  nodeC->localX = 0.0f;
  nodeC->localY = 20.0f;

  frame.addChild(root, a);
  frame.addChild(root, b);
  frame.addChild(root, c);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  FocusManager focus;
  focus.setActiveRoot(frame, output, root);
  focus.clearFocus(frame);
  focus.handleTab(frame, output, true);
  PM_CHECK(focus.focusedNode() == a, "first focus spatial");
  focus.handleTab(frame, output, true);
  PM_CHECK(focus.focusedNode() == b, "second focus spatial");
  focus.handleTab(frame, output, true);
  PM_CHECK(focus.focusedNode() == c, "third focus spatial");
}

PM_TEST(Focus, TabOrderIndex) {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  Node* rootNode = frame.getNode(root);
  rootNode->layout = LayoutType::None;

  NodeId a = makeNode(frame, 10.0f, 10.0f);
  NodeId b = makeNode(frame, 10.0f, 10.0f);
  NodeId c = makeNode(frame, 10.0f, 10.0f);

  Node* nodeA = frame.getNode(a);
  Node* nodeB = frame.getNode(b);
  Node* nodeC = frame.getNode(c);

  nodeA->focusable = true;
  nodeB->focusable = true;
  nodeC->focusable = true;

  nodeA->tabIndex = 2;
  nodeB->tabIndex = 0;
  nodeC->tabIndex = 1;

  frame.addChild(root, a);
  frame.addChild(root, b);
  frame.addChild(root, c);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  FocusManager focus;
  focus.setActiveRoot(frame, output, root);
  PM_CHECK(focus.focusedNode() == b, "tab index order");
}

PM_TEST(Focus, RebuildClearsMissing) {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  NodeId a = makeNode(frame, 10.0f, 10.0f);
  Node* nodeA = frame.getNode(a);
  nodeA->focusable = true;
  frame.addChild(root, a);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  FocusManager focus;
  focus.setActiveRoot(frame, output, root);
  focus.setFocus(frame, output, a);

  frame.destroyNode(a);
  engine.layout(frame, output);
  focus.updateAfterRebuild(frame, output);

  PM_CHECK(!focus.focusedNode().isValid(), "focus cleared after destroy");
}
