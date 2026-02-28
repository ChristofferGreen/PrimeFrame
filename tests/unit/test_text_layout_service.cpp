#include "PrimeFrame/TextLayoutService.h"

#include "third_party/doctest.h"

using namespace PrimeFrame;

TEST_SUITE_BEGIN("primeframe.text_layout_service");

TEST_CASE("service reuses measurement cache") {
  TextLayoutService service;
  TextShapeRequest request;
  request.text = "shared";
  request.style.size = 12.0f;
  request.wrap = WrapMode::Word;
  request.maxWidth = 80.0f;

  TextShapeResult first = service.measureText(request);
  CHECK_FALSE(first.fromCache);

  TextShapeResult second = service.measureText(request);
  CHECK(second.fromCache);

  TextShaperStats stats = service.measureStats();
  CHECK(stats.cacheMisses == 1);
  CHECK(stats.cacheHits == 1);
}

TEST_CASE("service caches null text runs and reports cache hits") {
  TextLayoutService service;
  TextShapeRequest request;
  request.text = "missing-glyph-run";
  request.style.size = 12.0f;

  uint32_t resolveCalls = 0;
  auto resolver = [&]() {
    resolveCalls++;
    return std::shared_ptr<PrimeManifest::TextRun>{};
  };

  bool firstFromCache = true;
  std::shared_ptr<PrimeManifest::TextRun> first = service.resolveTextRun(request, resolver, &firstFromCache);
  CHECK(first == nullptr);
  CHECK_FALSE(firstFromCache);

  bool secondFromCache = false;
  std::shared_ptr<PrimeManifest::TextRun> second = service.resolveTextRun(request, resolver, &secondFromCache);
  CHECK(second == nullptr);
  CHECK(secondFromCache);
  CHECK(resolveCalls == 1);

  TextRunCacheStats stats = service.textRunStats();
  CHECK(stats.cacheMisses == 1);
  CHECK(stats.cacheHits == 1);
}

TEST_SUITE_END();
