#include "PrimeFrame/TextShaping.h"

#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>

namespace PrimeFrame {

namespace {

uint64_t fnv1a(uint64_t seed, uint8_t byte) {
  constexpr uint64_t Prime = 1099511628211ull;
  seed ^= static_cast<uint64_t>(byte);
  seed *= Prime;
  return seed;
}

uint64_t hash_string(std::string const& value) {
  uint64_t hash = 1469598103934665603ull;
  for (unsigned char ch : value) {
    hash = fnv1a(hash, ch);
  }
  return hash;
}

uint64_t hash_float(float value) {
  return static_cast<uint64_t>(std::bit_cast<uint32_t>(value));
}

size_t hash_combine(size_t seed, size_t value) {
  return seed ^ (value + 0x9e3779b9u + (seed << 6u) + (seed >> 2u));
}

float resolve_line_height(float size, float lineHeight) {
  if (lineHeight > 0.0f) {
    return lineHeight;
  }
  return size * 1.2f;
}

} // namespace

bool TextShapeCacheKey::operator==(TextShapeCacheKey const& other) const {
  return text == other.text &&
         font == other.font &&
         size == other.size &&
         weight == other.weight &&
         slant == other.slant &&
         lineHeight == other.lineHeight &&
         tracking == other.tracking &&
         wrap == other.wrap &&
         maxWidth == other.maxWidth;
}

size_t TextShapeCacheKeyHash::operator()(TextShapeCacheKey const& key) const {
  size_t seed = 0;
  seed = hash_combine(seed, std::hash<std::string>{}(key.text));
  seed = hash_combine(seed, std::hash<uint32_t>{}(key.font));
  seed = hash_combine(seed, std::hash<uint32_t>{}(std::bit_cast<uint32_t>(key.size)));
  seed = hash_combine(seed, std::hash<uint32_t>{}(std::bit_cast<uint32_t>(key.weight)));
  seed = hash_combine(seed, std::hash<uint32_t>{}(std::bit_cast<uint32_t>(key.slant)));
  seed = hash_combine(seed, std::hash<uint32_t>{}(std::bit_cast<uint32_t>(key.lineHeight)));
  seed = hash_combine(seed, std::hash<uint32_t>{}(std::bit_cast<uint32_t>(key.tracking)));
  seed = hash_combine(seed, std::hash<uint8_t>{}(static_cast<uint8_t>(key.wrap)));
  seed = hash_combine(seed, std::hash<uint32_t>{}(std::bit_cast<uint32_t>(key.maxWidth)));
  return seed;
}

TextShapeCacheKey makeTextShapeCacheKey(TextShapeRequest const& request) {
  TextShapeCacheKey key;
  key.text = request.text;
  key.font = request.style.font;
  key.size = request.style.size;
  key.weight = request.style.weight;
  key.slant = request.style.slant;
  key.lineHeight = request.style.lineHeight;
  key.tracking = request.style.tracking;
  key.wrap = request.wrap;
  key.maxWidth = request.maxWidth;
  return key;
}

TextShapeResult TextShaper::shape(TextShapeRequest const& request) {
  TextShapeCacheKey key = makeTextShapeCacheKey(request);
  auto cacheIt = cache_.find(key);
  if (cacheIt != cache_.end()) {
    TextShapeResult cached = cacheIt->second;
    cached.fromCache = true;
    stats_.cacheHits++;
    return cached;
  }

  TextShapeResult result;
  result.layoutScale = 1.0f;
  result.contentHash = hash_string(key.text);
  result.contentHash ^= static_cast<uint64_t>(key.font);
  result.contentHash ^= hash_float(key.size) << 1u;
  result.contentHash ^= hash_float(key.weight) << 2u;
  result.contentHash ^= hash_float(key.slant) << 3u;
  result.contentHash ^= hash_float(key.tracking) << 4u;
  result.contentHash ^= hash_float(key.maxWidth) << 5u;
  result.contentHash ^= static_cast<uint64_t>(key.wrap) << 6u;

  if (key.text.empty()) {
    cache_.emplace(std::move(key), result);
    stats_.cacheMisses++;
    return result;
  }

  float lineHeight = resolve_line_height(key.size, key.lineHeight);
  float charAdvance = key.size * 0.6f + key.tracking;
  bool wrapEnabled = key.wrap != WrapMode::None && key.maxWidth > 0.0f;

  float lineWidth = 0.0f;
  float maxLineWidth = 0.0f;
  uint32_t lines = 1;

  auto flush_line = [&]() {
    maxLineWidth = std::max(maxLineWidth, lineWidth);
    lineWidth = 0.0f;
    lines++;
  };

  if (key.wrap == WrapMode::Character && wrapEnabled) {
    for (char ch : key.text) {
      if (ch == '\n') {
        flush_line();
        continue;
      }
      if (lineWidth > 0.0f && lineWidth + charAdvance > key.maxWidth) {
        flush_line();
      }
      lineWidth += charAdvance;
    }
  } else {
    size_t i = 0;
    while (i < key.text.size()) {
      if (key.text[i] == '\n') {
        flush_line();
        ++i;
        continue;
      }

      size_t wordStart = i;
      while (i < key.text.size() && key.text[i] != ' ' && key.text[i] != '\n') {
        ++i;
      }
      size_t wordEnd = i;
      float wordWidth = static_cast<float>(wordEnd - wordStart) * charAdvance;

      if (wrapEnabled && lineWidth > 0.0f && lineWidth + wordWidth > key.maxWidth) {
        flush_line();
      }

      if (wrapEnabled && wordWidth > key.maxWidth && key.wrap == WrapMode::Word) {
        for (size_t c = wordStart; c < wordEnd; ++c) {
          if (lineWidth > 0.0f && lineWidth + charAdvance > key.maxWidth) {
            flush_line();
          }
          lineWidth += charAdvance;
        }
      } else {
        lineWidth += wordWidth;
      }

      if (i < key.text.size() && key.text[i] == ' ') {
        if (!wrapEnabled || lineWidth + charAdvance <= key.maxWidth) {
          lineWidth += charAdvance;
        } else {
          flush_line();
        }
        ++i;
      }
    }
  }

  maxLineWidth = std::max(maxLineWidth, lineWidth);
  result.width = maxLineWidth;
  result.height = static_cast<float>(lines) * lineHeight;
  result.baseline = key.size * 0.8f;

  cache_.emplace(std::move(key), result);
  stats_.cacheMisses++;
  return result;
}

void TextShaper::clearCache() {
  cache_.clear();
  stats_ = {};
}

} // namespace PrimeFrame
