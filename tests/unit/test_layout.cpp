#include "PrimeFrame/Layout.h"
#include "PrimeFrame/Frame.h"

#include "third_party/doctest.h"

#include "test_helpers.hpp"

#include <cmath>

using namespace PrimeFrame;
using PrimeFrameTestHelpers::makeNode;
using PrimeFrameTestHelpers::makeRoot;
using PrimeFrameTestHelpers::addTestTheme;

namespace {
bool near(float a, float b, float eps = 0.01f) {
  return std::abs(a - b) < eps;
}
} // namespace

TEST_SUITE_BEGIN("primeframe.layout");

TEST_CASE("none positions") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 80.0f);
  NodeId child = makeNode(frame, 30.0f, 20.0f);
  frame.addChild(root, child);

  Node* childNode = frame.getNode(child);
  childNode->localX = 10.0f;
  childNode->localY = 5.0f;

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  LayoutOut const* childOut = output.get(child);
  REQUIRE(childOut);
  CHECK(near(childOut->absX, 10.0f));
  CHECK(near(childOut->absY, 5.0f));
}

TEST_CASE("vertical stack") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  Node* rootNode = frame.getNode(root);
  rootNode->layout = LayoutType::VerticalStack;
  rootNode->padding = Insets{2.0f, 2.0f, 2.0f, 2.0f};
  rootNode->gap = 4.0f;

  NodeId c1 = makeNode(frame, 20.0f, 10.0f);
  NodeId c2 = makeNode(frame, 20.0f, 15.0f);
  frame.addChild(root, c1);
  frame.addChild(root, c2);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  LayoutOut const* out1 = output.get(c1);
  LayoutOut const* out2 = output.get(c2);
  REQUIRE(out1);
  REQUIRE(out2);
  CHECK(near(out1->absY, 2.0f));
  CHECK(near(out2->absY, 2.0f + 10.0f + 4.0f));
}

TEST_CASE("horizontal stack") {
  Frame frame;
  NodeId root = makeRoot(frame, 120.0f, 60.0f);
  Node* rootNode = frame.getNode(root);
  rootNode->layout = LayoutType::HorizontalStack;
  rootNode->padding = Insets{3.0f, 3.0f, 3.0f, 3.0f};
  rootNode->gap = 5.0f;

  NodeId c1 = makeNode(frame, 20.0f, 10.0f);
  NodeId c2 = makeNode(frame, 20.0f, 10.0f);
  frame.addChild(root, c1);
  frame.addChild(root, c2);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  LayoutOut const* out1 = output.get(c1);
  LayoutOut const* out2 = output.get(c2);
  REQUIRE(out1);
  REQUIRE(out2);
  CHECK(near(out1->absX, 3.0f));
  CHECK(near(out2->absX, 3.0f + 20.0f + 5.0f));
}

TEST_CASE("overlay padding") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  Node* rootNode = frame.getNode(root);
  rootNode->layout = LayoutType::Overlay;
  rootNode->padding = Insets{4.0f, 6.0f, 0.0f, 0.0f};

  NodeId child = makeNode(frame, 20.0f, 30.0f);
  frame.addChild(root, child);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  LayoutOut const* out = output.get(child);
  REQUIRE(out);
  CHECK(near(out->absX, 4.0f));
  CHECK(near(out->absY, 6.0f));
}

TEST_CASE("viewport scroll") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 50.0f);
  Node* rootNode = frame.getNode(root);
  rootNode->layout = LayoutType::VerticalStack;
  rootNode->isViewport = true;
  rootNode->scrollY = 10.0f;

  NodeId child = makeNode(frame, 100.0f, 80.0f);
  frame.addChild(root, child);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  LayoutOut const* rootOut = output.get(root);
  LayoutOut const* childOut = output.get(child);
  REQUIRE(rootOut);
  REQUIRE(childOut);
  CHECK(rootOut->contentH >= 80.0f);
  CHECK(near(childOut->absY, -10.0f));
}

TEST_CASE("clip enabled") {
  Frame frame;
  NodeId root = makeRoot(frame, 50.0f, 50.0f);
  Node* rootNode = frame.getNode(root);
  rootNode->clipChildren = true;

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  LayoutOut const* rootOut = output.get(root);
  REQUIRE(rootOut);
  CHECK(rootOut->clipEnabled);
}

TEST_CASE("text measure") {
  Frame frame;
  NodeId root = frame.createNode();
  frame.addRoot(root);
  Node* rootNode = frame.getNode(root);
  rootNode->layout = LayoutType::None;

  ThemeId themeId = addTestTheme(frame, 10.0f);
  rootNode->theme = themeId;

  Primitive prim;
  prim.type = PrimitiveType::Text;
  prim.textBlock.text = "AAA";
  prim.textStyle.token = 0;
  PrimitiveId pid = frame.addPrimitive(prim);
  rootNode->primitives.push_back(pid);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  LayoutOut const* out = output.get(root);
  REQUIRE(out);
  CHECK(out->absW > 17.0f);
  CHECK(out->absW < 19.0f);
}

TEST_CASE("text measure wraps when max width is constrained") {
  Frame frame;
  NodeId root = frame.createNode();
  frame.addRoot(root);
  Node* rootNode = frame.getNode(root);
  REQUIRE(rootNode != nullptr);
  rootNode->layout = LayoutType::None;
  rootNode->theme = addTestTheme(frame, 10.0f);

  Primitive prim;
  prim.type = PrimitiveType::Text;
  prim.textBlock.text = "AAAAA";
  prim.textBlock.wrap = WrapMode::Character;
  prim.textBlock.maxWidth = 12.0f;
  prim.textStyle.token = 0;
  PrimitiveId pid = frame.addPrimitive(prim);
  rootNode->primitives.push_back(pid);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  LayoutOut const* out = output.get(root);
  REQUIRE(out != nullptr);
  CHECK(near(out->absW, 12.0f));
  CHECK(near(out->absH, 36.0f));
}

TEST_CASE("text measure handles explicit newline breaks") {
  Frame frame;
  NodeId root = frame.createNode();
  frame.addRoot(root);
  Node* rootNode = frame.getNode(root);
  REQUIRE(rootNode != nullptr);
  rootNode->layout = LayoutType::None;
  rootNode->theme = addTestTheme(frame, 10.0f);

  Primitive prim;
  prim.type = PrimitiveType::Text;
  prim.textBlock.text = "AA\nA";
  prim.textBlock.wrap = WrapMode::None;
  prim.textStyle.token = 0;
  PrimitiveId pid = frame.addPrimitive(prim);
  rootNode->primitives.push_back(pid);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  LayoutOut const* out = output.get(root);
  REQUIRE(out != nullptr);
  CHECK(near(out->absW, 12.0f));
  CHECK(near(out->absH, 24.0f));
}

TEST_CASE("text measure wraps words at word boundaries") {
  Frame frame;
  NodeId root = frame.createNode();
  frame.addRoot(root);
  Node* rootNode = frame.getNode(root);
  REQUIRE(rootNode != nullptr);
  rootNode->layout = LayoutType::None;
  rootNode->theme = addTestTheme(frame, 10.0f);

  Primitive prim;
  prim.type = PrimitiveType::Text;
  prim.textBlock.text = "AA BB";
  prim.textBlock.wrap = WrapMode::Word;
  prim.textBlock.maxWidth = 18.0f;
  prim.textStyle.token = 0;
  PrimitiveId pid = frame.addPrimitive(prim);
  rootNode->primitives.push_back(pid);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  LayoutOut const* out = output.get(root);
  REQUIRE(out != nullptr);
  CHECK(near(out->absW, 18.0f));
  CHECK(near(out->absH, 24.0f));
}

TEST_CASE("round rect") {
  RoundedRect rect = roundRect(0.4f, 1.4f, 10.4f, 11.4f, true);
  CHECK(rect.x0 == 0);
  CHECK(rect.y0 == 1);
  CHECK(rect.x1 == 10);
  CHECK(rect.y1 == 11);
}

TEST_CASE("round rect respects endpoints flag") {
  RoundedRect rect = roundRect(0.4f, 1.4f, 10.4f, 11.4f, false);
  CHECK(rect.x0 == 0);
  CHECK(rect.y0 == 1);
  CHECK(rect.x1 == 10);
  CHECK(rect.y1 == 11);
}

TEST_CASE("clip disabled when not requested") {
  Frame frame;
  NodeId root = makeRoot(frame, 50.0f, 50.0f);
  Node* rootNode = frame.getNode(root);
  rootNode->clipChildren = false;

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  LayoutOut const* rootOut = output.get(root);
  REQUIRE(rootOut);
  CHECK_FALSE(rootOut->clipEnabled);
}

TEST_CASE("viewport scroll shifts nested subtree") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 60.0f);
  Node* rootNode = frame.getNode(root);
  rootNode->layout = LayoutType::VerticalStack;
  rootNode->isViewport = true;
  rootNode->scrollY = 12.0f;

  NodeId child = makeNode(frame, 100.0f, 200.0f);
  NodeId grand = makeNode(frame, 20.0f, 10.0f);
  frame.addChild(root, child);
  frame.addChild(child, grand);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  LayoutOut const* childOut = output.get(child);
  LayoutOut const* grandOut = output.get(grand);
  LayoutOut const* rootOut = output.get(root);
  REQUIRE(childOut);
  REQUIRE(grandOut);
  REQUIRE(rootOut);
  CHECK(near(childOut->absY, rootOut->absY - 12.0f));
  CHECK(near(grandOut->absY, rootOut->absY - 12.0f));
}

TEST_CASE("clean none-layout subtrees are reused until dirtied") {
  Frame frame;
  NodeId root = makeRoot(frame, 200.0f, 120.0f);

  NodeId dirtyChild = makeNode(frame, 20.0f, 20.0f);
  NodeId cleanChild = makeNode(frame, 20.0f, 20.0f);
  NodeId cleanGrandchild = makeNode(frame, 10.0f, 10.0f);
  frame.addChild(root, dirtyChild);
  frame.addChild(root, cleanChild);
  frame.addChild(cleanChild, cleanGrandchild);

  frame.getNode(dirtyChild)->localX = 10.0f;
  frame.getNode(cleanChild)->localX = 60.0f;
  frame.getNode(cleanGrandchild)->localX = 5.0f;

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  LayoutOut const* cleanChildOut = output.get(cleanChild);
  LayoutOut const* cleanGrandchildOut = output.get(cleanGrandchild);
  REQUIRE(cleanChildOut);
  REQUIRE(cleanGrandchildOut);
  float cleanChildBefore = cleanChildOut->absX;
  float cleanGrandchildBefore = cleanGrandchildOut->absX;

  frame.clearNodeDirty(root);
  frame.clearNodeDirty(dirtyChild);
  frame.clearNodeDirty(cleanChild);
  frame.clearNodeDirty(cleanGrandchild);

  frame.getNode(dirtyChild)->localX = 18.0f;
  frame.markNodeDirty(dirtyChild, DirtyFlags::Layout);
  frame.getNode(cleanChild)->localX = 90.0f;
  frame.getNode(cleanGrandchild)->localX = 9.0f;

  engine.layout(frame, output);

  LayoutOut const* dirtyAfter = output.get(dirtyChild);
  LayoutOut const* cleanAfter = output.get(cleanChild);
  LayoutOut const* cleanGrandAfter = output.get(cleanGrandchild);
  REQUIRE(dirtyAfter);
  REQUIRE(cleanAfter);
  REQUIRE(cleanGrandAfter);
  CHECK(near(dirtyAfter->absX, 18.0f));
  CHECK(near(cleanAfter->absX, cleanChildBefore));
  CHECK(near(cleanGrandAfter->absX, cleanGrandchildBefore));

  frame.markNodeDirty(cleanChild, DirtyFlags::Layout);
  engine.layout(frame, output);

  cleanAfter = output.get(cleanChild);
  cleanGrandAfter = output.get(cleanGrandchild);
  REQUIRE(cleanAfter);
  REQUIRE(cleanGrandAfter);
  CHECK(near(cleanAfter->absX, 90.0f));
  CHECK(near(cleanGrandAfter->absX, 99.0f));
}

TEST_CASE("stack parents conservatively recompute siblings") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  Node* rootNode = frame.getNode(root);
  rootNode->layout = LayoutType::VerticalStack;

  NodeId first = makeNode(frame, 20.0f, 10.0f);
  NodeId second = makeNode(frame, 20.0f, 10.0f);
  frame.addChild(root, first);
  frame.addChild(root, second);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  frame.clearNodeDirty(root);
  frame.clearNodeDirty(first);
  frame.clearNodeDirty(second);

  frame.getNode(first)->sizeHint.height.preferred = 30.0f;
  frame.markNodeDirty(first, DirtyFlags::Layout);
  frame.getNode(second)->localX = 11.0f;

  engine.layout(frame, output);

  LayoutOut const* secondOut = output.get(second);
  REQUIRE(secondOut);
  CHECK(near(secondOut->absX, 11.0f));
}

TEST_CASE("vertical stack stretch remains deterministic across frames") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  Node* rootNode = frame.getNode(root);
  rootNode->layout = LayoutType::VerticalStack;

  NodeId first = makeNode(frame, 20.0f, 10.0f);
  NodeId second = makeNode(frame, 20.0f, 10.0f);
  frame.addChild(root, first);
  frame.addChild(root, second);

  Node* firstNode = frame.getNode(first);
  Node* secondNode = frame.getNode(second);
  REQUIRE(firstNode);
  REQUIRE(secondNode);
  firstNode->sizeHint.height.stretch = 1.0f;
  secondNode->sizeHint.height.stretch = 3.0f;

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  LayoutOut const* firstOut = output.get(first);
  LayoutOut const* secondOut = output.get(second);
  REQUIRE(firstOut);
  REQUIRE(secondOut);
  CHECK(near(firstOut->absH, 30.0f));
  CHECK(near(secondOut->absH, 70.0f));
  CHECK(near(secondOut->absY, 30.0f));

  frame.clearNodeDirty(root);
  frame.clearNodeDirty(first);
  frame.clearNodeDirty(second);

  frame.markNodeDirty(first, DirtyFlags::Layout);
  engine.layout(frame, output);

  firstOut = output.get(first);
  secondOut = output.get(second);
  REQUIRE(firstOut);
  REQUIRE(secondOut);
  CHECK(near(firstOut->absH, 30.0f));
  CHECK(near(secondOut->absH, 70.0f));
  CHECK(near(secondOut->absY, 30.0f));
}

TEST_CASE("layout diagnostics count recomputed visits") {
  Frame frame;
  NodeId root = makeRoot(frame, 120.0f, 80.0f);
  NodeId childA = makeNode(frame, 20.0f, 20.0f);
  NodeId childB = makeNode(frame, 20.0f, 20.0f);
  frame.addChild(root, childA);
  frame.addChild(root, childB);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);
  LayoutDiagnostics first = engine.diagnostics();
  CHECK(first.lastLayoutVisits >= 3);
  CHECK(first.totalLayoutVisits == first.lastLayoutVisits);

  frame.clearNodeDirty(root);
  frame.clearNodeDirty(childA);
  frame.clearNodeDirty(childB);

  engine.layout(frame, output);
  LayoutDiagnostics second = engine.diagnostics();
  CHECK(second.lastLayoutVisits == 0);
  CHECK(second.totalLayoutVisits == first.totalLayoutVisits);

  Node* childANode = frame.getNode(childA);
  REQUIRE(childANode != nullptr);
  childANode->localX = 9.0f;
  frame.markNodeDirty(childA, DirtyFlags::Layout);
  engine.layout(frame, output);

  LayoutDiagnostics third = engine.diagnostics();
  CHECK(third.lastLayoutVisits >= 1);
  CHECK(third.lastLayoutVisits < first.lastLayoutVisits);
  CHECK(third.totalLayoutVisits ==
        first.totalLayoutVisits + static_cast<uint64_t>(third.lastLayoutVisits));
}

TEST_SUITE_END();
