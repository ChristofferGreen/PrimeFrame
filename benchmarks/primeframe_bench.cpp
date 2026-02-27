#include "PrimeFrame/Benchmark.h"

#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string_view>

using namespace PrimeFrame;

namespace {

bool parse_uint_arg(char const* value, uint32_t& out) {
  if (!value) {
    return false;
  }
  char* end = nullptr;
  unsigned long parsed = std::strtoul(value, &end, 10);
  if (end == value || (end && *end != '\0')) {
    return false;
  }
  out = static_cast<uint32_t>(parsed);
  return true;
}

void print_usage(std::string_view program) {
  std::cout << "Usage: " << program
            << " [--warmup N] [--frames N] [--static N] [--medium N] [--stress N]\n";
}

} // namespace

int main(int argc, char** argv) {
  BenchmarkOptions options;

  for (int i = 1; i < argc; ++i) {
    std::string_view arg = argv[i];
    auto parse_next = [&](uint32_t& out) -> bool {
      if (i + 1 >= argc) {
        return false;
      }
      ++i;
      return parse_uint_arg(argv[i], out);
    };

    if (arg == "--warmup") {
      if (!parse_next(options.warmupFrames)) {
        print_usage(argv[0]);
        return 1;
      }
    } else if (arg == "--frames") {
      if (!parse_next(options.measuredFrames)) {
        print_usage(argv[0]);
        return 1;
      }
    } else if (arg == "--static") {
      if (!parse_next(options.staticNodeCount)) {
        print_usage(argv[0]);
        return 1;
      }
    } else if (arg == "--medium") {
      if (!parse_next(options.mediumDynamicNodeCount)) {
        print_usage(argv[0]);
        return 1;
      }
    } else if (arg == "--stress") {
      if (!parse_next(options.stressNodeCount)) {
        print_usage(argv[0]);
        return 1;
      }
    } else {
      print_usage(argv[0]);
      return 1;
    }
  }

  std::vector<BenchmarkResult> results = runBenchmarks(options);

  std::cout << std::left << std::setw(16) << "Scenario" << std::right << std::setw(12) << "Nodes"
            << std::setw(12) << "Prims" << std::setw(12) << "Cmds" << std::setw(14) << "Layout(ms)"
            << std::setw(14) << "Flatten(ms)" << std::setw(14) << "Frame(ms)" << "\n";
  std::cout << std::string(94, '-') << "\n";

  std::cout << std::fixed << std::setprecision(3);
  for (BenchmarkResult const& result : results) {
    std::cout << std::left << std::setw(16) << result.scenarioName << std::right << std::setw(12)
              << result.nodeCount << std::setw(12) << result.primitiveCount << std::setw(12)
              << result.commandCount << std::setw(14) << result.averageLayoutMs << std::setw(14)
              << result.averageFlattenMs << std::setw(14) << result.averageFrameMs << "\n";
  }

  return 0;
}
