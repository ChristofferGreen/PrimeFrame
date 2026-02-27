#include "PrimeFrame/Flatten.h"
#include "PrimeFrame/Layout.h"

#include "third_party/doctest.h"

#include "test_helpers.hpp"

#include <cmath>

using namespace PrimeFrame;
using PrimeFrameTestHelpers::makeNode;
using PrimeFrameTestHelpers::makeRoot;
using PrimeFrameTestHelpers::addTestTheme;

TEST_SUITE_BEGIN("primeframe.flatten");

TEST_CASE("traversal order") {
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

  CHECK(batch.commands.size() == 3);
  CHECK(batch.commands[0].type == CommandType::Rect);
}

TEST_CASE("visibility skip") {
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
  CHECK(batch.commands.empty());
}

TEST_CASE("clip emission") {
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
  REQUIRE(!batch.commands.empty());
  CHECK(batch.commands[0].clipEnabled);
}

TEST_CASE("rounding") {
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
  CHECK(batch.commands[0].x0 == 0);
  CHECK(batch.commands[0].y0 == 1);
}

TEST_CASE("image placeholder") {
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

  CHECK(batch.commands.size() == 1);
  CHECK(batch.commands[0].type == CommandType::ImagePlaceholder);
}

TEST_CASE("theme resolution") {
  Frame frame;
  ThemeId themeId = addTestTheme(frame, 16.0f);

  NodeId root = makeRoot(frame, 20.0f, 20.0f);
  Node* rootNode = frame.getNode(root);
  rootNode->theme = themeId;

  Primitive prim;
  prim.type = PrimitiveType::Text;
  prim.textBlock.text = "Hello";
  prim.textBlock.wrap = WrapMode::Character;
  prim.textBlock.maxWidth = 48.0f;
  prim.textStyle.token = 0;
  prim.textStyle.overrideStyle.size = 24.0f;
  PrimitiveId pid = frame.addPrimitive(prim);
  rootNode->primitives.push_back(pid);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  RenderBatch batch;
  flattenToRenderBatch(frame, output, batch);

  REQUIRE(batch.commands.size() == 1);
  CHECK(std::abs(batch.commands[0].textStyle.size - 24.0f) < 0.001f);
  CHECK(batch.commands[0].textWrap == WrapMode::Character);
  CHECK(std::abs(batch.commands[0].textMaxWidth - 48.0f) < 0.001f);
}

TEST_CASE("revision reuse") {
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
  options.bumpRevision = false;
  flattenToRenderBatch(frame, output, batch, options);
  uint64_t firstRevision = batch.revision;

  frame.clearNodeDirty(root);
  frame.clearPrimitiveDirty(pid);

  options.bumpRevision = true;
  options.reuseOptimized = true;
  flattenToRenderBatch(frame, output, batch, options);

  CHECK(batch.revision == firstRevision);
  CHECK(batch.reuseOptimized);
}

TEST_CASE("revision increments from dirty state, not option toggle") {
  Frame frame;
  NodeId root = makeRoot(frame, 20.0f, 20.0f);
  Node* rootNode = frame.getNode(root);
  REQUIRE(rootNode);

  Primitive prim;
  prim.type = PrimitiveType::Rect;
  PrimitiveId pid = frame.addPrimitive(prim);
  rootNode->primitives.push_back(pid);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  RenderBatch batch;
  FlattenOptions options;
  options.bumpRevision = false;
  flattenToRenderBatch(frame, output, batch, options);
  uint64_t revisionBefore = batch.revision;

  frame.clearNodeDirty(root);
  frame.clearPrimitiveDirty(pid);

  rootNode->localX = 7.0f;
  frame.markNodeDirty(root, DirtyFlags::Layout);
  engine.layout(frame, output);

  flattenToRenderBatch(frame, output, batch, options);
  CHECK(batch.revision == revisionBefore + 1);
}

TEST_CASE("no-change frame keeps revision stable with reuse optimized") {
  Frame frame;
  NodeId root = makeRoot(frame, 30.0f, 30.0f);
  Node* rootNode = frame.getNode(root);
  REQUIRE(rootNode);

  Primitive prim;
  prim.type = PrimitiveType::Rect;
  prim.width = 12.0f;
  prim.height = 12.0f;
  PrimitiveId pid = frame.addPrimitive(prim);
  rootNode->primitives.push_back(pid);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  RenderBatch batch;
  FlattenOptions options;
  options.reuseOptimized = true;

  flattenToRenderBatch(frame, output, batch, options);
  uint64_t stableRevision = batch.revision;
  REQUIRE(batch.commands.size() == 1);
  DrawCommand stableCommand = batch.commands[0];

  frame.clearNodeDirty(root);
  frame.clearPrimitiveDirty(pid);

  flattenToRenderBatch(frame, output, batch, options);

  CHECK(batch.reuseOptimized);
  CHECK(batch.usedCommandRangePatch);
  CHECK(batch.patchedSubtreeCount == 0);
  CHECK(batch.revision == stableRevision);
  REQUIRE(batch.commands.size() == 1);
  CHECK(batch.commands[0].x0 == stableCommand.x0);
  CHECK(batch.commands[0].y0 == stableCommand.y0);
  CHECK(batch.commands[0].x1 == stableCommand.x1);
  CHECK(batch.commands[0].y1 == stableCommand.y1);
}

TEST_CASE("reuse optimized remains safe when frame becomes dirty") {
  Frame frame;
  NodeId root = makeRoot(frame, 30.0f, 30.0f);
  Node* rootNode = frame.getNode(root);
  REQUIRE(rootNode);

  Primitive prim;
  prim.type = PrimitiveType::Rect;
  PrimitiveId pid = frame.addPrimitive(prim);
  rootNode->primitives.push_back(pid);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  RenderBatch batch;
  FlattenOptions options;
  options.reuseOptimized = true;

  flattenToRenderBatch(frame, output, batch, options);
  uint64_t firstRevision = batch.revision;

  frame.clearNodeDirty(root);
  frame.clearPrimitiveDirty(pid);
  rootNode->localX = 9.0f;
  frame.markNodeDirty(root, DirtyFlags::Layout);
  engine.layout(frame, output);

  flattenToRenderBatch(frame, output, batch, options);

  CHECK(batch.reuseOptimized);
  CHECK(batch.revision == firstRevision + 1);
  CHECK(batch.usedCommandRangePatch);
  CHECK(batch.patchedSubtreeCount == 1);
}

TEST_CASE("flatten diagnostics track updates and optimized reuse hit rate") {
  Frame frame;
  NodeId root = makeRoot(frame, 30.0f, 30.0f);
  Node* rootNode = frame.getNode(root);
  REQUIRE(rootNode != nullptr);

  Primitive prim;
  prim.type = PrimitiveType::Rect;
  PrimitiveId pid = frame.addPrimitive(prim);
  rootNode->primitives.push_back(pid);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  RenderBatch batch;
  FlattenOptions options;
  options.reuseOptimized = true;

  flattenToRenderBatch(frame, output, batch, options);
  CHECK(batch.diagnostics.lastCommandUpdates == 1);
  CHECK(batch.diagnostics.commandUpdates == 1);
  CHECK(batch.diagnostics.optimizedReuseAttempts == 1);
  CHECK(batch.diagnostics.optimizedReuseHits == 0);
  CHECK(batch.diagnostics.optimizedReuseHitRate() == doctest::Approx(0.0));

  frame.clearNodeDirty(root);
  frame.clearPrimitiveDirty(pid);

  flattenToRenderBatch(frame, output, batch, options);
  CHECK(batch.diagnostics.lastCommandUpdates == 0);
  CHECK(batch.diagnostics.commandUpdates == 1);
  CHECK(batch.diagnostics.optimizedReuseAttempts == 2);
  CHECK(batch.diagnostics.optimizedReuseHits == 1);
  CHECK(batch.diagnostics.optimizedReuseHitRate() == doctest::Approx(0.5));

  rootNode->localX = 6.0f;
  frame.markNodeDirty(root, DirtyFlags::Layout);
  engine.layout(frame, output);

  flattenToRenderBatch(frame, output, batch, options);
  CHECK(batch.diagnostics.lastCommandUpdates == 1);
  CHECK(batch.diagnostics.commandUpdates == 2);
  CHECK(batch.diagnostics.optimizedReuseAttempts == 3);
  CHECK(batch.diagnostics.optimizedReuseHits == 2);
  CHECK(batch.diagnostics.optimizedReuseHitRate() == doctest::Approx(2.0 / 3.0));

  batch.clear();
  CHECK(batch.diagnostics.commandUpdates == 0);
  CHECK(batch.diagnostics.optimizedReuseAttempts == 0);
  CHECK(batch.diagnostics.optimizedReuseHits == 0);
}

TEST_CASE("command range patch updates dirty subtree only") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  NodeId childA = makeNode(frame, 20.0f, 20.0f);
  NodeId childB = makeNode(frame, 20.0f, 20.0f);
  frame.addChild(root, childA);
  frame.addChild(root, childB);

  frame.getNode(childA)->localX = 5.0f;
  frame.getNode(childB)->localX = 25.0f;

  Primitive prim;
  prim.type = PrimitiveType::Rect;
  PrimitiveId pidA = frame.addPrimitive(prim);
  PrimitiveId pidB = frame.addPrimitive(prim);
  frame.getNode(childA)->primitives.push_back(pidA);
  frame.getNode(childB)->primitives.push_back(pidB);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  RenderBatch batch;
  flattenToRenderBatch(frame, output, batch);
  REQUIRE(batch.commands.size() == 2);
  int childBX0Before = batch.commands[1].x0;

  frame.clearNodeDirty(root);
  frame.clearNodeDirty(childA);
  frame.clearNodeDirty(childB);
  frame.clearPrimitiveDirty(pidA);
  frame.clearPrimitiveDirty(pidB);

  frame.getNode(childA)->localX = 11.0f;
  frame.markNodeDirty(childA, DirtyFlags::Layout);
  frame.getNode(childB)->localX = 44.0f;

  engine.layout(frame, output);
  flattenToRenderBatch(frame, output, batch);

  CHECK(batch.usedCommandRangePatch);
  CHECK(batch.patchedSubtreeCount == 1);
  REQUIRE(batch.commands.size() == 2);
  CHECK(batch.commands[0].x0 == 11);
  CHECK(batch.commands[1].x0 == childBX0Before);
}

TEST_CASE("root list change falls back to full flatten rebuild") {
  Frame frame;
  NodeId rootA = makeRoot(frame, 40.0f, 40.0f);
  Primitive prim;
  prim.type = PrimitiveType::Rect;
  PrimitiveId pidA = frame.addPrimitive(prim);
  frame.getNode(rootA)->primitives.push_back(pidA);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  RenderBatch batch;
  flattenToRenderBatch(frame, output, batch);
  REQUIRE(batch.commands.size() == 1);

  frame.clearNodeDirty(rootA);
  frame.clearPrimitiveDirty(pidA);

  NodeId rootB = makeRoot(frame, 40.0f, 40.0f);
  PrimitiveId pidB = frame.addPrimitive(prim);
  frame.getNode(rootB)->primitives.push_back(pidB);

  engine.layout(frame, output);
  flattenToRenderBatch(frame, output, batch);

  CHECK_FALSE(batch.usedCommandRangePatch);
  CHECK(batch.commands.size() == 2);
}

TEST_SUITE_END();
