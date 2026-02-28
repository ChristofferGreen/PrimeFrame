#pragma once

#include "PrimeFrame/Frame.h"
#include "PrimeFrame/TextLayoutService.h"
#include "PrimeFrame/Types.h"

#include <cstdint>
#include <span>
#include <vector>

namespace PrimeFrame {

struct LayoutOut {
  float absX = 0.0f;
  float absY = 0.0f;
  float absW = 0.0f;
  float absH = 0.0f;
  bool visible = true;

  bool clipEnabled = false;
  float clipX0 = 0.0f;
  float clipY0 = 0.0f;
  float clipX1 = 0.0f;
  float clipY1 = 0.0f;

  float contentW = 0.0f;
  float contentH = 0.0f;

  uint32_t localOrder = 0;
  ThemeId theme = DefaultThemeId;
};

struct LayoutOutput {
  std::vector<LayoutOut> nodes;

  LayoutOut const* get(NodeId id) const;
  LayoutOut* get(NodeId id);
};

struct LayoutOptions {
  float rootWidth = 0.0f;
  float rootHeight = 0.0f;
};

struct LayoutMeasureResult {
  float width = 0.0f;
  float height = 0.0f;
  float contentW = 0.0f;
  float contentH = 0.0f;
};

struct LayoutDiagnostics {
  uint64_t totalLayoutVisits = 0;
  uint32_t lastLayoutVisits = 0;
};

class LayoutEngine {
public:
  void layout(Frame const& frame, LayoutOutput& output, LayoutOptions const& options = {});
  LayoutDiagnostics diagnostics() const { return diagnostics_; }
  void resetDiagnostics() { diagnostics_ = {}; }

private:
  LayoutOutput cachedOutput_;
  std::vector<uint8_t> explicitDirtyScratch_;
  std::vector<int8_t> subtreeDirtyStateScratch_;
  std::vector<LayoutMeasureResult> measuredScratch_;
  std::vector<uint8_t> measureStateScratch_;
  std::vector<uint32_t> cachedGenerations_;
  TextLayoutService textLayoutService_{};
  LayoutDiagnostics diagnostics_{};
  LayoutOptions cachedOptions_{};
  bool hasCachedLayout_ = false;
};

struct RoundedRect {
  int x0 = 0;
  int y0 = 0;
  int x1 = 0;
  int y1 = 0;
};

RoundedRect roundRect(float x, float y, float w, float h);
RoundedRect roundRect(float x0, float y0, float x1, float y1, bool endpoints);

} // namespace PrimeFrame
