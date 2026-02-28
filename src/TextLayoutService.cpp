#include "PrimeFrame/TextLayoutService.h"

namespace PrimeFrame {

TextShapeResult TextLayoutService::measureText(TextShapeRequest const& request) {
  return shaper_.shape(request);
}

std::shared_ptr<PrimeManifest::TextRun> TextLayoutService::resolveTextRun(
    TextShapeRequest const& request,
    std::function<std::shared_ptr<PrimeManifest::TextRun>()> const& resolver,
    bool* fromCache) {
  TextShapeCacheKey key = makeTextShapeCacheKey(request);
  auto cacheIt = textRunCache_.find(key);
  if (cacheIt != textRunCache_.end()) {
    if (fromCache != nullptr) {
      *fromCache = true;
    }
    textRunStats_.cacheHits++;
    return cacheIt->second;
  }

  if (fromCache != nullptr) {
    *fromCache = false;
  }
  std::shared_ptr<PrimeManifest::TextRun> run;
  if (resolver) {
    run = resolver();
  }
  textRunCache_.emplace(std::move(key), run);
  textRunStats_.cacheMisses++;
  return run;
}

void TextLayoutService::clearCaches() {
  shaper_.clearCache();
  textRunCache_.clear();
  textRunStats_ = {};
}

} // namespace PrimeFrame
