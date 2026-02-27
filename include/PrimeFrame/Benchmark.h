#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace PrimeFrame {

struct BenchmarkOptions {
  uint32_t warmupFrames = 5;
  uint32_t measuredFrames = 30;
  uint32_t staticNodeCount = 4096;
  uint32_t mediumDynamicNodeCount = 8192;
  uint32_t stressNodeCount = 250000;
};

struct BenchmarkResult {
  std::string scenarioName;
  uint32_t nodeCount = 0;
  uint32_t primitiveCount = 0;
  uint32_t commandCount = 0;
  double averageLayoutMs = 0.0;
  double averageFlattenMs = 0.0;
  double averageFrameMs = 0.0;
};

std::vector<BenchmarkResult> runBenchmarks(BenchmarkOptions const& options = {});

} // namespace PrimeFrame
