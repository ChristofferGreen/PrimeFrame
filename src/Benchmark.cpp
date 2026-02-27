#include "PrimeFrame/Benchmark.h"

#include "PrimeFrame/Flatten.h"
#include "PrimeFrame/Frame.h"
#include "PrimeFrame/Layout.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <vector>

namespace PrimeFrame {

namespace {

struct DynamicNode {
  NodeId id{};
  float baseX = 0.0f;
  float amplitude = 0.0f;
  float phaseOffset = 0.0f;
};

struct BenchmarkScene {
  Frame frame;
  LayoutEngine layoutEngine;
  LayoutOutput layoutOutput;
  RenderBatch renderBatch;
  LayoutOptions layoutOptions{};
  std::vector<DynamicNode> dynamicNodes;
};

Primitive makeRectPrimitive() {
  Primitive primitive;
  primitive.type = PrimitiveType::Rect;
  primitive.width = 8.0f;
  primitive.height = 8.0f;
  return primitive;
}

NodeId addRectNode(Frame& frame, NodeId parent, float x, float y, float width, float height) {
  NodeId nodeId = frame.createNode();
  Node* node = frame.getNode(nodeId);
  if (!node) {
    return NodeId{};
  }

  node->layout = LayoutType::None;
  node->localX = x;
  node->localY = y;
  node->sizeHint.width.preferred = width;
  node->sizeHint.height.preferred = height;

  Primitive primitive = makeRectPrimitive();
  primitive.width = width;
  primitive.height = height;
  PrimitiveId primitiveId = frame.addPrimitive(primitive);
  node->primitives.push_back(primitiveId);

  frame.addChild(parent, nodeId);
  return nodeId;
}

BenchmarkScene buildStaticScene(uint32_t itemCount) {
  BenchmarkScene scene;
  scene.layoutOptions.rootWidth = 2048.0f;
  scene.layoutOptions.rootHeight = 2048.0f;

  NodeId root = scene.frame.createNode();
  scene.frame.addRoot(root);
  Node* rootNode = scene.frame.getNode(root);
  if (!rootNode) {
    return scene;
  }
  rootNode->layout = LayoutType::None;
  rootNode->sizeHint.width.preferred = scene.layoutOptions.rootWidth;
  rootNode->sizeHint.height.preferred = scene.layoutOptions.rootHeight;

  uint32_t columns = static_cast<uint32_t>(std::max(1.0, std::ceil(std::sqrt(static_cast<double>(itemCount)))));
  for (uint32_t i = 0; i < itemCount; ++i) {
    uint32_t xIndex = i % columns;
    uint32_t yIndex = i / columns;
    addRectNode(scene.frame, root, static_cast<float>(xIndex) * 10.0f, static_cast<float>(yIndex) * 10.0f,
                8.0f, 8.0f);
  }

  return scene;
}

BenchmarkScene buildMediumDynamicScene(uint32_t itemCount) {
  BenchmarkScene scene = buildStaticScene(itemCount);
  scene.dynamicNodes.reserve(itemCount / 8u + 1u);

  NodeId root = scene.frame.roots().empty() ? NodeId{} : scene.frame.roots().front();
  Node const* rootNode = scene.frame.getNode(root);
  if (!rootNode) {
    return scene;
  }

  uint32_t index = 0;
  for (NodeId child : rootNode->children) {
    if ((index % 8u) == 0u) {
      DynamicNode dynamic;
      dynamic.id = child;
      dynamic.baseX = static_cast<float>(index % 128u) * 10.0f;
      dynamic.amplitude = 2.0f + static_cast<float>(index % 5u);
      dynamic.phaseOffset = static_cast<float>(index % 31u) * 0.1f;
      scene.dynamicNodes.push_back(dynamic);
    }
    ++index;
  }

  return scene;
}

BenchmarkScene buildStressScene(uint32_t itemCount) {
  BenchmarkScene scene = buildStaticScene(itemCount);
  scene.layoutOptions.rootWidth = 10000.0f;
  scene.layoutOptions.rootHeight = 10000.0f;
  return scene;
}

void advanceMediumDynamicScene(BenchmarkScene& scene, uint32_t frameIndex) {
  for (DynamicNode const& dynamic : scene.dynamicNodes) {
    Node* node = scene.frame.getNode(dynamic.id);
    if (!node) {
      continue;
    }
    float phase = static_cast<float>(frameIndex) * 0.15f + dynamic.phaseOffset;
    node->localX = dynamic.baseX + std::sin(phase) * dynamic.amplitude;
    scene.frame.markNodeDirty(dynamic.id, DirtyFlags::Layout);
  }
}

BenchmarkResult runScene(std::string scenarioName, BenchmarkScene& scene, BenchmarkOptions options,
                         bool dynamic) {
  if (options.measuredFrames == 0) {
    options.measuredFrames = 1;
  }

  using Clock = std::chrono::steady_clock;
  using Ms = std::chrono::duration<double, std::milli>;

  double totalLayoutMs = 0.0;
  double totalFlattenMs = 0.0;
  double totalFrameMs = 0.0;
  uint32_t totalFrames = options.warmupFrames + options.measuredFrames;

  for (uint32_t frameIndex = 0; frameIndex < totalFrames; ++frameIndex) {
    if (dynamic) {
      advanceMediumDynamicScene(scene, frameIndex);
    }

    auto frameStart = Clock::now();
    auto layoutStart = Clock::now();
    scene.layoutEngine.layout(scene.frame, scene.layoutOutput, scene.layoutOptions);
    auto layoutEnd = Clock::now();

    auto flattenStart = Clock::now();
    flattenToRenderBatch(scene.frame, scene.layoutOutput, scene.renderBatch);
    auto flattenEnd = Clock::now();
    auto frameEnd = flattenEnd;

    if (frameIndex >= options.warmupFrames) {
      totalLayoutMs += std::chrono::duration_cast<Ms>(layoutEnd - layoutStart).count();
      totalFlattenMs += std::chrono::duration_cast<Ms>(flattenEnd - flattenStart).count();
      totalFrameMs += std::chrono::duration_cast<Ms>(frameEnd - frameStart).count();
    }
  }

  BenchmarkResult result;
  result.scenarioName = std::move(scenarioName);
  result.nodeCount = static_cast<uint32_t>(scene.frame.nodeCount());
  result.primitiveCount = static_cast<uint32_t>(scene.frame.primitives().size());
  result.commandCount = static_cast<uint32_t>(scene.renderBatch.commands.size());
  result.averageLayoutMs = totalLayoutMs / static_cast<double>(options.measuredFrames);
  result.averageFlattenMs = totalFlattenMs / static_cast<double>(options.measuredFrames);
  result.averageFrameMs = totalFrameMs / static_cast<double>(options.measuredFrames);
  return result;
}

} // namespace

std::vector<BenchmarkResult> runBenchmarks(BenchmarkOptions const& options) {
  BenchmarkOptions resolved = options;
  resolved.staticNodeCount = std::max(1u, resolved.staticNodeCount);
  resolved.mediumDynamicNodeCount = std::max(1u, resolved.mediumDynamicNodeCount);
  resolved.stressNodeCount = std::max(1u, resolved.stressNodeCount);

  std::vector<BenchmarkResult> results;
  results.reserve(3);

  BenchmarkScene staticScene = buildStaticScene(resolved.staticNodeCount);
  results.push_back(runScene("static-ui", staticScene, resolved, false));

  BenchmarkScene mediumDynamicScene = buildMediumDynamicScene(resolved.mediumDynamicNodeCount);
  results.push_back(runScene("medium-dynamic", mediumDynamicScene, resolved, true));

  BenchmarkScene stressScene = buildStressScene(resolved.stressNodeCount);
  results.push_back(runScene("stress", stressScene, resolved, false));

  return results;
}

} // namespace PrimeFrame
