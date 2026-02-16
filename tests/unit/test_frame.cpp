#include "PrimeFrame/Frame.h"
#include "test_harness.hpp"

using namespace PrimeFrame;

PM_TEST(Frame, CreateDestroy) {
  Frame frame;
  NodeId node = frame.createNode();
  PM_CHECK(node.isValid(), "node created");
  PM_CHECK(frame.getNode(node) != nullptr, "node accessible");
  PM_CHECK(frame.destroyNode(node), "node destroyed");
  PM_CHECK(frame.getNode(node) == nullptr, "node removed");
}

PM_TEST(Frame, ParentChild) {
  Frame frame;
  NodeId parent = frame.createNode();
  NodeId child = frame.createNode();

  PM_CHECK(frame.addChild(parent, child), "add child");
  Node const* parentNode = frame.getNode(parent);
  Node const* childNode = frame.getNode(child);
  PM_CHECK(parentNode && parentNode->children.size() == 1, "parent has child");
  PM_CHECK(childNode && childNode->parent == parent, "child has parent");

  PM_CHECK(frame.removeChild(parent, child), "remove child");
  parentNode = frame.getNode(parent);
  childNode = frame.getNode(child);
  PM_CHECK(parentNode && parentNode->children.empty(), "parent child removed");
  PM_CHECK(childNode && !childNode->parent.isValid(), "child parent cleared");
}

PM_TEST(Frame, Roots) {
  Frame frame;
  NodeId root = frame.createNode();
  frame.addRoot(root);
  PM_CHECK(frame.roots().size() == 1, "root added");
  PM_CHECK(frame.moveRootToFront(root), "move root");
  PM_CHECK(frame.removeRoot(root), "remove root");
  PM_CHECK(frame.roots().empty(), "root removed");
}

PM_TEST(Frame, PreventCycles) {
  Frame frame;
  NodeId a = frame.createNode();
  NodeId b = frame.createNode();
  NodeId c = frame.createNode();

  PM_CHECK(frame.addChild(a, b), "a->b");
  PM_CHECK(frame.addChild(b, c), "b->c");
  PM_CHECK(!frame.addChild(c, a), "cycle rejected");
}

PM_TEST(Frame, SetParentToRoot) {
  Frame frame;
  NodeId a = frame.createNode();
  NodeId b = frame.createNode();
  frame.addChild(a, b);
  PM_CHECK(frame.setParent(b, NodeId{}), "parent cleared");
  PM_CHECK(frame.roots().size() == 1, "child became root");
}
