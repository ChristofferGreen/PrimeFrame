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

TEST_CASE("active root moves to front and focuses within root") {
  Frame frame;
  NodeId rootA = makeRoot(frame, 100.0f, 100.0f);
  NodeId rootB = makeRoot(frame, 100.0f, 100.0f);

  NodeId nodeA = makeNode(frame, 10.0f, 10.0f);
  NodeId nodeB = makeNode(frame, 10.0f, 10.0f);
  frame.getNode(nodeA)->focusable = true;
  frame.getNode(nodeB)->focusable = true;
  frame.addChild(rootA, nodeA);
  frame.addChild(rootB, nodeB);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  FocusManager focus;
  focus.setActiveRoot(frame, output, rootB);

  CHECK(focus.focusedNode() == nodeB);
  REQUIRE(frame.roots().size() == 2);
  CHECK(frame.roots().back() == rootB);
}

TEST_CASE("rebuild clears focus when node becomes invisible") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  NodeId focusNode = makeNode(frame, 10.0f, 10.0f);
  Node* nodePtr = frame.getNode(focusNode);
  nodePtr->focusable = true;
  frame.addChild(root, focusNode);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  FocusManager focus;
  focus.setActiveRoot(frame, output, root);
  focus.setFocus(frame, output, focusNode);
  CHECK(focus.focusedNode() == focusNode);

  nodePtr->visible = false;
  engine.layout(frame, output);
  focus.updateAfterRebuild(frame, output);

  CHECK(!focus.focusedNode().isValid());
}

TEST_CASE("focus skips nodes outside clip") {
  Frame frame;
  NodeId root = makeRoot(frame, 50.0f, 50.0f);
  Node* rootNode = frame.getNode(root);
  rootNode->layout = LayoutType::None;
  rootNode->clipChildren = true;

  NodeId inside = makeNode(frame, 10.0f, 10.0f);
  NodeId outside = makeNode(frame, 10.0f, 10.0f);
  Node* insideNode = frame.getNode(inside);
  Node* outsideNode = frame.getNode(outside);
  insideNode->focusable = true;
  outsideNode->focusable = true;
  insideNode->localX = 2.0f;
  insideNode->localY = 2.0f;
  outsideNode->localX = 60.0f;
  outsideNode->localY = 60.0f;

  frame.addChild(root, inside);
  frame.addChild(root, outside);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  FocusManager focus;
  focus.setActiveRoot(frame, output, root);

  CHECK(focus.focusedNode() == inside);
}

TEST_CASE("tab order wraps backward") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  Node* rootNode = frame.getNode(root);
  rootNode->layout = LayoutType::None;

  NodeId a = makeNode(frame, 10.0f, 10.0f);
  NodeId b = makeNode(frame, 10.0f, 10.0f);
  NodeId c = makeNode(frame, 10.0f, 10.0f);
  frame.getNode(a)->focusable = true;
  frame.getNode(b)->focusable = true;
  frame.getNode(c)->focusable = true;

  frame.getNode(a)->localX = 0.0f;
  frame.getNode(a)->localY = 0.0f;
  frame.getNode(b)->localX = 20.0f;
  frame.getNode(b)->localY = 0.0f;
  frame.getNode(c)->localX = 40.0f;
  frame.getNode(c)->localY = 0.0f;

  frame.addChild(root, a);
  frame.addChild(root, b);
  frame.addChild(root, c);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  FocusManager focus;
  focus.setActiveRoot(frame, output, root);
  CHECK(focus.focusedNode() == a);
  focus.handleTab(frame, output, true);
  CHECK(focus.focusedNode() == b);
  focus.handleTab(frame, output, false);
  CHECK(focus.focusedNode() == a);
  focus.handleTab(frame, output, false);
  CHECK(focus.focusedNode() == c);
}

TEST_CASE("focus includes partially clipped node") {
  Frame frame;
  NodeId root = makeRoot(frame, 50.0f, 50.0f);
  Node* rootNode = frame.getNode(root);
  rootNode->layout = LayoutType::None;
  rootNode->clipChildren = true;

  NodeId partial = makeNode(frame, 20.0f, 20.0f);
  Node* partialNode = frame.getNode(partial);
  partialNode->focusable = true;
  partialNode->localX = 40.0f;
  partialNode->localY = 40.0f;
  frame.addChild(root, partial);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  FocusManager focus;
  focus.setActiveRoot(frame, output, root);

  CHECK(focus.focusedNode() == partial);
}

TEST_CASE("handleTab defaults to last root") {
  Frame frame;
  NodeId rootA = makeRoot(frame, 100.0f, 100.0f);
  NodeId rootB = makeRoot(frame, 100.0f, 100.0f);

  NodeId nodeA = makeNode(frame, 10.0f, 10.0f);
  NodeId nodeB = makeNode(frame, 10.0f, 10.0f);
  frame.getNode(nodeA)->focusable = true;
  frame.getNode(nodeB)->focusable = true;
  frame.addChild(rootA, nodeA);
  frame.addChild(rootB, nodeB);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  FocusManager focus;
  focus.handleTab(frame, output, true);
  CHECK(focus.focusedNode() == nodeB);
}

TEST_SUITE_END();
