#include "PrimeFrame/TextShaping.h"

#include "third_party/doctest.h"

using namespace PrimeFrame;

TEST_SUITE_BEGIN("primeframe.text_shaping");

TEST_CASE("cache key includes wrap and max width") {
  TextShapeRequest request;
  request.text = "Prime";
  request.style.font = 3;
  request.style.size = 16.0f;
  request.style.weight = 450.0f;
  request.style.slant = 0.0f;
  request.style.lineHeight = 18.0f;
  request.style.tracking = 0.2f;
  request.wrap = WrapMode::Word;
  request.maxWidth = 120.0f;

  TextShapeCacheKey base = makeTextShapeCacheKey(request);

  request.wrap = WrapMode::Character;
  TextShapeCacheKey wrapChanged = makeTextShapeCacheKey(request);
  CHECK(base != wrapChanged);

  request.wrap = WrapMode::Word;
  request.maxWidth = 121.0f;
  TextShapeCacheKey widthChanged = makeTextShapeCacheKey(request);
  CHECK(base != widthChanged);
}

TEST_CASE("text shaper caches results by key") {
  TextShaper shaper;
  TextShapeRequest request;
  request.text = "Cache me";
  request.style.size = 14.0f;
  request.style.tracking = 0.0f;
  request.wrap = WrapMode::Word;
  request.maxWidth = 80.0f;

  TextShapeResult first = shaper.shape(request);
  CHECK_FALSE(first.fromCache);
  TextShaperStats firstStats = shaper.stats();
  CHECK(firstStats.cacheMisses == 1);
  CHECK(firstStats.cacheHits == 0);

  TextShapeResult second = shaper.shape(request);
  CHECK(second.fromCache);
  TextShaperStats secondStats = shaper.stats();
  CHECK(secondStats.cacheMisses == 1);
  CHECK(secondStats.cacheHits == 1);
  CHECK(second.width == first.width);
  CHECK(second.height == first.height);

  request.maxWidth = 40.0f;
  TextShapeResult third = shaper.shape(request);
  CHECK_FALSE(third.fromCache);
  TextShaperStats thirdStats = shaper.stats();
  CHECK(thirdStats.cacheMisses == 2);
  CHECK(thirdStats.cacheHits == 1);
}

TEST_SUITE_END();
