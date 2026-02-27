#pragma once

#include "PrimeFrame/Frame.h"
#include "PrimeFrame/Theme.h"

#include <cstdint>
#include <string>
#include <unordered_map>

namespace PrimeFrame {

struct TextShapeCacheKey {
  std::string text;
  FontId font = 0;
  float size = 14.0f;
  float weight = 400.0f;
  float slant = 0.0f;
  float lineHeight = 0.0f;
  float tracking = 0.0f;
  WrapMode wrap = WrapMode::Word;
  float maxWidth = 0.0f;

  bool operator==(TextShapeCacheKey const& other) const;
  bool operator!=(TextShapeCacheKey const& other) const { return !(*this == other); }
};

struct TextShapeCacheKeyHash {
  size_t operator()(TextShapeCacheKey const& key) const;
};

struct TextShapeRequest {
  std::string text;
  ResolvedTextStyle style{};
  WrapMode wrap = WrapMode::Word;
  float maxWidth = 0.0f;
};

struct TextShapeResult {
  float width = 0.0f;
  float height = 0.0f;
  float baseline = 0.0f;
  float layoutScale = 1.0f;
  uint64_t contentHash = 0;
  bool fromCache = false;
};

struct TextShaperStats {
  uint64_t cacheHits = 0;
  uint64_t cacheMisses = 0;
};

TextShapeCacheKey makeTextShapeCacheKey(TextShapeRequest const& request);

class TextShaper {
public:
  TextShapeResult shape(TextShapeRequest const& request);
  void clearCache();
  TextShaperStats stats() const { return stats_; }

private:
  std::unordered_map<TextShapeCacheKey, TextShapeResult, TextShapeCacheKeyHash> cache_;
  TextShaperStats stats_{};
};

} // namespace PrimeFrame
