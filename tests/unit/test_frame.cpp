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

TEST_CASE("reparent removes from previous parent and roots") {
  Frame frame;
  NodeId rootA = frame.createNode();
  NodeId rootB = frame.createNode();
  NodeId child = frame.createNode();

  frame.addRoot(rootA);
  frame.addRoot(rootB);
  frame.addRoot(child);
  CHECK(frame.roots().size() == 3);

  CHECK(frame.addChild(rootA, child));
  CHECK(frame.roots().size() == 2);
  Node const* rootANode = frame.getNode(rootA);
  Node const* childNode = frame.getNode(child);
  REQUIRE(rootANode);
  REQUIRE(childNode);
  CHECK(rootANode->children.size() == 1);
  CHECK(childNode->parent == rootA);

  CHECK(frame.addChild(rootB, child));
  rootANode = frame.getNode(rootA);
  Node const* rootBNode = frame.getNode(rootB);
  childNode = frame.getNode(child);
  REQUIRE(rootANode);
  REQUIRE(rootBNode);
  REQUIRE(childNode);
  CHECK(rootANode->children.empty());
  CHECK(rootBNode->children.size() == 1);
  CHECK(childNode->parent == rootB);
}

TEST_CASE("destroy clears child parent without adding roots") {
  Frame frame;
  NodeId parent = frame.createNode();
  NodeId child = frame.createNode();
  frame.addRoot(parent);
  CHECK(frame.addChild(parent, child));
  CHECK(frame.roots().size() == 1);

  CHECK(frame.destroyNode(parent));
  Node const* childNode = frame.getNode(child);
  REQUIRE(childNode);
  CHECK(!childNode->parent.isValid());
  CHECK(frame.roots().empty());
}

TEST_CASE("remove child fails when not present") {
  Frame frame;
  NodeId parent = frame.createNode();
  NodeId child = frame.createNode();

  CHECK_FALSE(frame.removeChild(parent, child));

  frame.addChild(parent, child);
  CHECK(frame.removeChild(parent, child));
  CHECK_FALSE(frame.removeChild(parent, child));
}

TEST_CASE("move root to front fails when not a root") {
  Frame frame;
  NodeId root = frame.createNode();
  NodeId nonRoot = frame.createNode();
  frame.addRoot(root);

  CHECK_FALSE(frame.moveRootToFront(nonRoot));
  CHECK(frame.moveRootToFront(root));
  CHECK(frame.roots().back() == root);
}

TEST_CASE("add root detaches from parent") {
  Frame frame;
  NodeId parent = frame.createNode();
  NodeId child = frame.createNode();
  frame.addRoot(parent);
  CHECK(frame.addChild(parent, child));
  Node const* parentNode = frame.getNode(parent);
  REQUIRE(parentNode);
  CHECK(parentNode->children.size() == 1);

  frame.addRoot(child);
  parentNode = frame.getNode(parent);
  Node const* childNode = frame.getNode(child);
  REQUIRE(parentNode);
  REQUIRE(childNode);
  CHECK(parentNode->children.empty());
  CHECK(!childNode->parent.isValid());
}

TEST_CASE("set parent returns false for invalid parent") {
  Frame frame;
  NodeId child = frame.createNode();
  NodeId invalidParent{1234, 1};

  CHECK_FALSE(frame.setParent(child, invalidParent));
  CHECK(frame.roots().empty());
}

TEST_CASE("destroy root removes from roots list") {
  Frame frame;
  NodeId rootA = frame.createNode();
  NodeId rootB = frame.createNode();
  frame.addRoot(rootA);
  frame.addRoot(rootB);
  CHECK(frame.roots().size() == 2);

  CHECK(frame.destroyNode(rootA));
  CHECK(frame.roots().size() == 1);
  CHECK(frame.roots().front() == rootB);
}

TEST_CASE("add child is no-op when already attached") {
  Frame frame;
  NodeId parent = frame.createNode();
  NodeId child = frame.createNode();
  frame.addRoot(parent);
  frame.addChild(parent, child);

  Node const* parentNode = frame.getNode(parent);
  REQUIRE(parentNode);
  CHECK(parentNode->children.size() == 1);

  CHECK(frame.addChild(parent, child));
  parentNode = frame.getNode(parent);
  REQUIRE(parentNode);
  CHECK(parentNode->children.size() == 1);
}

TEST_CASE("node dirty flags propagate across hierarchy mutations") {
  Frame frame;
  NodeId parent = frame.createNode();
  NodeId child = frame.createNode();

  CHECK(frame.nodeDirtyFlags(parent) == DirtyFlags::All);
  CHECK(frame.nodeDirtyFlags(child) == DirtyFlags::All);

  frame.clearNodeDirty(parent);
  frame.clearNodeDirty(child);

  CHECK(frame.addChild(parent, child));
  CHECK(frame.nodeDirtyFlags(parent) == DirtyFlags::All);
  CHECK(frame.nodeDirtyFlags(child) == DirtyFlags::All);

  frame.clearNodeDirty(parent);
  frame.clearNodeDirty(child);

  CHECK(frame.removeChild(parent, child));
  CHECK(frame.nodeDirtyFlags(parent) == DirtyFlags::All);
  CHECK(frame.nodeDirtyFlags(child) == DirtyFlags::All);
}

TEST_CASE("invalid hierarchy mutations do not set dirty flags") {
  Frame frame;
  NodeId parent = frame.createNode();
  NodeId child = frame.createNode();
  NodeId invalid{1234u, 1u};

  frame.clearNodeDirty(parent);
  frame.clearNodeDirty(child);

  CHECK_FALSE(frame.removeChild(parent, child));
  CHECK_FALSE(frame.addChild(parent, invalid));
  CHECK_FALSE(frame.setParent(invalid, parent));

  CHECK(frame.nodeDirtyFlags(parent) == DirtyFlags::None);
  CHECK(frame.nodeDirtyFlags(child) == DirtyFlags::None);
}

TEST_CASE("root mutations mark node dirty") {
  Frame frame;
  NodeId rootA = frame.createNode();
  NodeId rootB = frame.createNode();

  frame.clearNodeDirty(rootA);
  frame.clearNodeDirty(rootB);

  frame.addRoot(rootA);
  CHECK(frame.nodeDirtyFlags(rootA) == DirtyFlags::All);

  frame.clearNodeDirty(rootA);
  frame.addRoot(rootB);
  frame.clearNodeDirty(rootA);
  frame.clearNodeDirty(rootB);

  CHECK(frame.moveRootToFront(rootA));
  CHECK(frame.nodeDirtyFlags(rootA) == DirtyFlags::All);
  CHECK(frame.nodeDirtyFlags(rootB) == DirtyFlags::None);

  frame.clearNodeDirty(rootA);
  CHECK(frame.removeRoot(rootA));
  CHECK(frame.nodeDirtyFlags(rootA) == DirtyFlags::All);
}

TEST_CASE("manual mark and clear helpers update dirty flags") {
  Frame frame;
  NodeId node = frame.createNode();
  frame.clearNodeDirty(node);
  CHECK(frame.nodeDirtyFlags(node) == DirtyFlags::None);

  frame.markNodeDirty(node, DirtyFlags::Layout);
  CHECK(frame.nodeDirtyFlags(node) == DirtyFlags::Layout);

  Primitive primitive;
  primitive.dirtyFlags = DirtyFlags::None;
  PrimitiveId primitiveId = frame.addPrimitive(primitive);
  CHECK(frame.primitiveDirtyFlags(primitiveId) == DirtyFlags::All);

  frame.clearPrimitiveDirty(primitiveId);
  CHECK(frame.primitiveDirtyFlags(primitiveId) == DirtyFlags::None);

  frame.markPrimitiveDirty(primitiveId, DirtyFlags::Visual | DirtyFlags::Input);
  CHECK(frame.primitiveDirtyFlags(primitiveId) == (DirtyFlags::Visual | DirtyFlags::Input));
}

TEST_SUITE_END();
