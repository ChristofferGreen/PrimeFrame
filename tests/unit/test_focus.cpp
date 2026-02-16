#include "PrimeFrame/Focus.h"
#include "PrimeFrame/Layout.h"

#include "third_party/doctest.h"

#include "test_helpers.hpp"

using namespace PrimeFrame;
using PrimeFrameTestHelpers::makeNode;
using PrimeFrameTestHelpers::makeRoot;

TEST_SUITE_BEGIN("primeframe.focus");

TEST_CASE("tab order spatial") {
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
  CHECK(focus.focusedNode() == a);
  focus.handleTab(frame, output, true);
  CHECK(focus.focusedNode() == b);
  focus.handleTab(frame, output, true);
  CHECK(focus.focusedNode() == c);
}

TEST_CASE("tab order index") {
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
  CHECK(focus.focusedNode() == b);
}

TEST_CASE("rebuild clears missing") {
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

  CHECK(!focus.focusedNode().isValid());
}

TEST_SUITE_END();
