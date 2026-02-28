#pragma once

#include "PrimeFrame/TextShaping.h"

#include <cstdint>
#include <functional>
#include <memory>
#include <unordered_map>

namespace PrimeManifest {
struct TextRun;
}

namespace PrimeFrame {

struct TextRunCacheStats {
  uint64_t cacheHits = 0;
  uint64_t cacheMisses = 0;
};

class TextLayoutService {
public:
  TextShapeResult measureText(TextShapeRequest const& request);
  std::shared_ptr<PrimeManifest::TextRun> resolveTextRun(
      TextShapeRequest const& request,
      std::function<std::shared_ptr<PrimeManifest::TextRun>()> const& resolver,
      bool* fromCache = nullptr);
  void clearCaches();

  TextShaperStats measureStats() const { return shaper_.stats(); }
  TextRunCacheStats textRunStats() const { return textRunStats_; }

private:
  TextShaper shaper_;
  std::unordered_map<TextShapeCacheKey, std::shared_ptr<PrimeManifest::TextRun>, TextShapeCacheKeyHash> textRunCache_;
  TextRunCacheStats textRunStats_{};
};

} // namespace PrimeFrame
