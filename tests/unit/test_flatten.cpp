#include "PrimeFrame/Flatten.h"
#include "PrimeFrame/Layout.h"
#include "test_harness.hpp"
#include "test_helpers.hpp"

#include <cmath>

using namespace PrimeFrame;
using PrimeFrameTestHelpers::makeNode;
using PrimeFrameTestHelpers::makeRoot;
using PrimeFrameTestHelpers::addTestTheme;

PM_TEST(Flatten, TraversalOrder) {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  NodeId child1 = makeNode(frame, 10.0f, 10.0f);
  NodeId child2 = makeNode(frame, 10.0f, 10.0f);
  frame.addChild(root, child1);
  frame.addChild(root, child2);

  Primitive primRoot;
  primRoot.type = PrimitiveType::Rect;
  PrimitiveId rootPid = frame.addPrimitive(primRoot);
  frame.getNode(root)->primitives.push_back(rootPid);

  Primitive primChild;
  primChild.type = PrimitiveType::Rect;
  PrimitiveId childPid1 = frame.addPrimitive(primChild);
  PrimitiveId childPid2 = frame.addPrimitive(primChild);
  frame.getNode(child1)->primitives.push_back(childPid1);
  frame.getNode(child2)->primitives.push_back(childPid2);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  RenderBatch batch;
  flattenToRenderBatch(frame, output, batch);

  PM_CHECK(batch.commands.size() == 3, "three commands");
  PM_CHECK(batch.commands[0].type == CommandType::Rect, "root first");
}

PM_TEST(Flatten, VisibilitySkip) {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  NodeId child = makeNode(frame, 10.0f, 10.0f);
  Node* childNode = frame.getNode(child);
  childNode->visible = false;
  frame.addChild(root, child);

  Primitive prim;
  prim.type = PrimitiveType::Rect;
  PrimitiveId pid = frame.addPrimitive(prim);
  childNode->primitives.push_back(pid);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  RenderBatch batch;
  flattenToRenderBatch(frame, output, batch);
  PM_CHECK(batch.commands.empty(), "invisible skipped");
}

PM_TEST(Flatten, ClipEmission) {
  Frame frame;
  NodeId root = makeRoot(frame, 50.0f, 50.0f);
  Node* rootNode = frame.getNode(root);
  rootNode->clipChildren = true;

  Primitive prim;
  prim.type = PrimitiveType::Rect;
  PrimitiveId pid = frame.addPrimitive(prim);
  rootNode->primitives.push_back(pid);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  RenderBatch batch;
  flattenToRenderBatch(frame, output, batch);
  PM_CHECK(!batch.commands.empty(), "command emitted");
  PM_CHECK(batch.commands[0].clipEnabled, "clip enabled");
}

PM_TEST(Flatten, Rounding) {
  Frame frame;
  NodeId root = makeRoot(frame, 10.4f, 10.4f);
  Node* rootNode = frame.getNode(root);
  rootNode->localX = 0.4f;
  rootNode->localY = 1.4f;

  Primitive prim;
  prim.type = PrimitiveType::Rect;
  prim.width = 10.0f;
  prim.height = 10.0f;
  PrimitiveId pid = frame.addPrimitive(prim);
  rootNode->primitives.push_back(pid);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  RenderBatch batch;
  flattenToRenderBatch(frame, output, batch);
  PM_CHECK(batch.commands[0].x0 == 0, "rounded x0");
  PM_CHECK(batch.commands[0].y0 == 1, "rounded y0");
}

PM_TEST(Flatten, ImagePlaceholder) {
  Frame frame;
  NodeId root = makeRoot(frame, 10.0f, 10.0f);
  Node* rootNode = frame.getNode(root);

  Primitive prim;
  prim.type = PrimitiveType::Image;
  PrimitiveId pid = frame.addPrimitive(prim);
  rootNode->primitives.push_back(pid);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  RenderBatch batch;
  FlattenOptions options;
  options.emitImagePlaceholder = true;
  flattenToRenderBatch(frame, output, batch, options);

  PM_CHECK(batch.commands.size() == 1, "placeholder emitted");
  PM_CHECK(batch.commands[0].type == CommandType::ImagePlaceholder, "placeholder type");
}

PM_TEST(Flatten, ThemeResolution) {
  Frame frame;
  ThemeId themeId = addTestTheme(frame, 16.0f);

  NodeId root = makeRoot(frame, 20.0f, 20.0f);
  Node* rootNode = frame.getNode(root);
  rootNode->theme = themeId;

  Primitive prim;
  prim.type = PrimitiveType::Text;
  prim.textBlock.text = "Hello";
  prim.textStyle.token = 0;
  prim.textStyle.overrideStyle.size = 24.0f;
  PrimitiveId pid = frame.addPrimitive(prim);
  rootNode->primitives.push_back(pid);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  RenderBatch batch;
  flattenToRenderBatch(frame, output, batch);

  PM_CHECK(batch.commands.size() == 1, "text command emitted");
  PM_CHECK(std::abs(batch.commands[0].textStyle.size - 24.0f) < 0.001f, "text override size");
}

PM_TEST(Flatten, RevisionReuse) {
  Frame frame;
  NodeId root = makeRoot(frame, 10.0f, 10.0f);
  Node* rootNode = frame.getNode(root);

  Primitive prim;
  prim.type = PrimitiveType::Rect;
  PrimitiveId pid = frame.addPrimitive(prim);
  rootNode->primitives.push_back(pid);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  RenderBatch batch;
  FlattenOptions options;
  options.bumpRevision = true;
  flattenToRenderBatch(frame, output, batch, options);
  uint64_t firstRevision = batch.revision;

  options.bumpRevision = false;
  options.reuseOptimized = true;
  flattenToRenderBatch(frame, output, batch, options);

  PM_CHECK(batch.revision == firstRevision, "revision unchanged");
  PM_CHECK(batch.reuseOptimized, "reuse optimized flag");
}
