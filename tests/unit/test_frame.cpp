#include "PrimeFrame/Frame.h"

#include "third_party/doctest.h"

using namespace PrimeFrame;

TEST_SUITE_BEGIN("primeframe.frame");

TEST_CASE("create destroy") {
  Frame frame;
  NodeId node = frame.createNode();
  CHECK(node.isValid());
  CHECK(frame.getNode(node) != nullptr);
  CHECK(frame.destroyNode(node));
  CHECK(frame.getNode(node) == nullptr);
}

TEST_CASE("parent child") {
  Frame frame;
  NodeId parent = frame.createNode();
  NodeId child = frame.createNode();

  CHECK(frame.addChild(parent, child));
  Node const* parentNode = frame.getNode(parent);
  Node const* childNode = frame.getNode(child);
  REQUIRE(parentNode);
  REQUIRE(childNode);
  CHECK(parentNode->children.size() == 1);
  CHECK(childNode->parent == parent);

  CHECK(frame.removeChild(parent, child));
  parentNode = frame.getNode(parent);
  childNode = frame.getNode(child);
  REQUIRE(parentNode);
  REQUIRE(childNode);
  CHECK(parentNode->children.empty());
  CHECK(!childNode->parent.isValid());
}

TEST_CASE("roots") {
  Frame frame;
  NodeId root = frame.createNode();
  frame.addRoot(root);
  CHECK(frame.roots().size() == 1);
  CHECK(frame.moveRootToFront(root));
  CHECK(frame.removeRoot(root));
  CHECK(frame.roots().empty());
}

TEST_CASE("prevent cycles") {
  Frame frame;
  NodeId a = frame.createNode();
  NodeId b = frame.createNode();
  NodeId c = frame.createNode();

  CHECK(frame.addChild(a, b));
  CHECK(frame.addChild(b, c));
  CHECK(!frame.addChild(c, a));
}

TEST_CASE("set parent to root") {
  Frame frame;
  NodeId a = frame.createNode();
  NodeId b = frame.createNode();
  frame.addChild(a, b);
  CHECK(frame.setParent(b, NodeId{}));
  CHECK(frame.roots().size() == 1);
}

TEST_SUITE_END();
