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
  options.bumpRevision = true;
  flattenToRenderBatch(frame, output, batch, options);
  uint64_t firstRevision = batch.revision;

  options.bumpRevision = false;
  options.reuseOptimized = true;
  flattenToRenderBatch(frame, output, batch, options);

  CHECK(batch.revision == firstRevision);
  CHECK(batch.reuseOptimized);
}

TEST_SUITE_END();
