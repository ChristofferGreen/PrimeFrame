#include "PrimeFrame/Benchmark.h"

#include "third_party/doctest.h"

using namespace PrimeFrame;

TEST_SUITE_BEGIN("primeframe.benchmark");

TEST_CASE("benchmarks include required scenarios") {
  BenchmarkOptions options;
  options.warmupFrames = 0;
  options.measuredFrames = 1;
  options.staticNodeCount = 64;
  options.mediumDynamicNodeCount = 128;
  options.stressNodeCount = 1024;

  std::vector<BenchmarkResult> results = runBenchmarks(options);
  REQUIRE(results.size() == 3);

  CHECK(results[0].scenarioName == "static-ui");
  CHECK(results[1].scenarioName == "medium-dynamic");
  CHECK(results[2].scenarioName == "stress");
  CHECK(results[2].nodeCount >= 1024);
  CHECK(results[2].commandCount > 0);
}

TEST_CASE("benchmark measured frames clamp from zero") {
  BenchmarkOptions options;
  options.warmupFrames = 0;
  options.measuredFrames = 0;
  options.staticNodeCount = 16;
  options.mediumDynamicNodeCount = 16;
  options.stressNodeCount = 16;

  std::vector<BenchmarkResult> results = runBenchmarks(options);
  REQUIRE(results.size() == 3);

  for (BenchmarkResult const& result : results) {
    CHECK(result.averageLayoutMs >= 0.0);
    CHECK(result.averageFlattenMs >= 0.0);
    CHECK(result.averageFrameMs >= 0.0);
  }
}

TEST_SUITE_END();
