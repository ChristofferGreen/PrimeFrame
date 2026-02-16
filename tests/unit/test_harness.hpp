#pragma once

#include <algorithm>
#include <iostream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace PrimeFrameTest {

struct TestCase {
  const char* group = "";
  const char* name = "";
  void (*fn)() = nullptr;
};

inline std::vector<TestCase>& registry() {
  static std::vector<TestCase> tests;
  return tests;
}

inline int& failure_count() {
  static int failures = 0;
  return failures;
}

inline void fail(const char* file, int line, const char* msg) {
  std::cerr << "FAIL: " << msg << " (" << file << ":" << line << ")\n";
  ++failure_count();
}

struct Registrar {
  Registrar(const char* group, const char* name, void (*fn)()) {
    registry().push_back(TestCase{group, name, fn});
  }
};

} // namespace PrimeFrameTest

#define PF_CONCAT_INNER(a, b) a##b
#define PF_CONCAT(a, b) PF_CONCAT_INNER(a, b)

#define PF_CHECK(cond, msg) do { \
  if (!(cond)) { \
    PrimeFrameTest::fail(__FILE__, __LINE__, msg); \
  } \
} while (0)

#define PF_TEST(group, name) \
  static void PF_CONCAT(pf_test_fn_, PF_CONCAT(group, PF_CONCAT(_, name)))(); \
  static PrimeFrameTest::Registrar \
      PF_CONCAT(pf_test_reg_, PF_CONCAT(group, PF_CONCAT(_, name)))(#group, #name, \
      &PF_CONCAT(pf_test_fn_, PF_CONCAT(group, PF_CONCAT(_, name)))); \
  static void PF_CONCAT(pf_test_fn_, PF_CONCAT(group, PF_CONCAT(_, name)))()
