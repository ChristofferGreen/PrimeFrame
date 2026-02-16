#include "PrimeFrame/Layout.h"
#include "PrimeFrame/Frame.h"
#include "test_harness.hpp"
#include "test_helpers.hpp"

#include <cmath>

using namespace PrimeFrame;
using PrimeFrameTestHelpers::makeNode;
using PrimeFrameTestHelpers::makeRoot;
using PrimeFrameTestHelpers::addTestTheme;

static bool near(float a, float b, float eps = 0.01f) {
  return std::abs(a - b) < eps;
}

PM_TEST(Layout, NonePositions) {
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
  PM_CHECK(childOut && near(childOut->absX, 10.0f), "child x");
  PM_CHECK(childOut && near(childOut->absY, 5.0f), "child y");
}

PM_TEST(Layout, VerticalStack) {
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
  PM_CHECK(out1 && near(out1->absY, 2.0f), "stack first y");
  PM_CHECK(out2 && near(out2->absY, 2.0f + 10.0f + 4.0f), "stack second y");
}

PM_TEST(Layout, HorizontalStack) {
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
  PM_CHECK(out1 && near(out1->absX, 3.0f), "stack first x");
  PM_CHECK(out2 && near(out2->absX, 3.0f + 20.0f + 5.0f), "stack second x");
}

PM_TEST(Layout, OverlayPadding) {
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
  PM_CHECK(out && near(out->absX, 4.0f), "overlay padding x");
  PM_CHECK(out && near(out->absY, 6.0f), "overlay padding y");
}

PM_TEST(Layout, ViewportScroll) {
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
  PM_CHECK(rootOut && rootOut->contentH >= 80.0f, "viewport content height");
  PM_CHECK(childOut && near(childOut->absY, -10.0f), "viewport scroll offset");
}

PM_TEST(Layout, ClipEnabled) {
  Frame frame;
  NodeId root = makeRoot(frame, 50.0f, 50.0f);
  Node* rootNode = frame.getNode(root);
  rootNode->clipChildren = true;

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  LayoutOut const* rootOut = output.get(root);
  PM_CHECK(rootOut && rootOut->clipEnabled, "clip enabled");
}

PM_TEST(Layout, TextMeasure) {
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
  PM_CHECK(out && out->absW > 17.0f && out->absW < 19.0f, "text width measured");
}

PM_TEST(Layout, RoundRect) {
  RoundedRect rect = roundRect(0.4f, 1.4f, 10.4f, 11.4f, true);
  PM_CHECK(rect.x0 == 0 && rect.y0 == 1, "rounded start");
  PM_CHECK(rect.x1 == 10 && rect.y1 == 11, "rounded end");
}
