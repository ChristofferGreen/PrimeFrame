#include "PrimeFrame/Layout.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace PrimeFrame {

constexpr DirtyFlags LayoutDirtyMask = DirtyFlags::Structure | DirtyFlags::Layout | DirtyFlags::Visual;

static float clamp_axis(float value, SizeAxis const& axis) {
  if (axis.min.has_value()) {
    value = std::max(value, *axis.min);
  }
  if (axis.max.has_value()) {
    value = std::min(value, *axis.max);
  }
  if (value < 0.0f) {
    value = 0.0f;
  }
  return value;
}

static float resolve_preferred(float content, SizeAxis const& axis) {
  if (axis.preferred.has_value()) {
    return *axis.preferred;
  }
  return content;
}

static float resolve_line_height(float size, float lineHeight) {
  if (lineHeight > 0.0f) {
    return lineHeight;
  }
  return size * 1.2f;
}

struct TextMetrics {
  float width = 0.0f;
  float height = 0.0f;
  uint32_t lines = 0;
};

static TextMetrics measure_text(TextBlock const& block, TextStyleRef const& styleRef, Frame const& frame, ThemeId themeId) {
  TextMetrics metrics;
  if (block.text.empty()) {
    return metrics;
  }

  float size = 14.0f;
  float tracking = 0.0f;
  float lineHeight = 0.0f;

  Theme const* theme = frame.getTheme(themeId);
  if (!theme) {
    theme = frame.getTheme(DefaultThemeId);
  }

  if (theme && !theme->textStyles.empty()) {
    size_t idx = static_cast<size_t>(styleRef.token);
    if (idx >= theme->textStyles.size()) {
      idx = 0;
    }
    TextStyle const& base = theme->textStyles[idx];
    size = base.size;
    tracking = base.tracking;
    lineHeight = base.lineHeight;
  }

  if (styleRef.overrideStyle.size.has_value()) {
    size = *styleRef.overrideStyle.size;
  }
  if (styleRef.overrideStyle.tracking.has_value()) {
    tracking = *styleRef.overrideStyle.tracking;
  }
  if (styleRef.overrideStyle.lineHeight.has_value()) {
    lineHeight = *styleRef.overrideStyle.lineHeight;
  }

  float resolvedLineHeight = resolve_line_height(size, lineHeight);
  float charAdvance = size * 0.6f + tracking;
  float maxWidth = block.maxWidth;
  bool wrapEnabled = block.wrap != WrapMode::None && maxWidth > 0.0f;

  float lineWidth = 0.0f;
  float maxLineWidth = 0.0f;
  uint32_t lines = 1;

  auto flush_line = [&]() {
    maxLineWidth = std::max(maxLineWidth, lineWidth);
    lineWidth = 0.0f;
    ++lines;
  };

  if (block.wrap == WrapMode::Character && wrapEnabled) {
    for (char ch : block.text) {
      if (ch == '\n') {
        flush_line();
        continue;
      }
      if (lineWidth > 0.0f && lineWidth + charAdvance > maxWidth) {
        flush_line();
      }
      lineWidth += charAdvance;
    }
  } else {
    size_t i = 0;
    while (i < block.text.size()) {
      if (block.text[i] == '\n') {
        flush_line();
        ++i;
        continue;
      }

      size_t wordStart = i;
      while (i < block.text.size() && block.text[i] != ' ' && block.text[i] != '\n') {
        ++i;
      }
      size_t wordEnd = i;
      float wordWidth = static_cast<float>(wordEnd - wordStart) * charAdvance;

      if (wrapEnabled && lineWidth > 0.0f && lineWidth + wordWidth > maxWidth) {
        flush_line();
      }

      if (wrapEnabled && wordWidth > maxWidth && block.wrap == WrapMode::Word) {
        for (size_t c = wordStart; c < wordEnd; ++c) {
          if (lineWidth > 0.0f && lineWidth + charAdvance > maxWidth) {
            flush_line();
          }
          lineWidth += charAdvance;
        }
      } else {
        lineWidth += wordWidth;
      }

      if (i < block.text.size() && block.text[i] == ' ') {
        if (!wrapEnabled || lineWidth + charAdvance <= maxWidth) {
          lineWidth += charAdvance;
        } else {
          flush_line();
        }
        ++i;
      }
    }
  }

  maxLineWidth = std::max(maxLineWidth, lineWidth);
  metrics.lines = lines;
  metrics.width = maxLineWidth;
  metrics.height = resolvedLineHeight * static_cast<float>(lines);
  return metrics;
}

static void primitive_extents(Frame const& frame, Node const& node, float& outW, float& outH) {
  outW = 0.0f;
  outH = 0.0f;
  ThemeId themeId = node.theme == DefaultThemeId ? DefaultThemeId : node.theme;

  for (PrimitiveId pid : node.primitives) {
    Primitive const* prim = frame.getPrimitive(pid);
    if (!prim) {
      continue;
    }
    float primW = prim->width;
    float primH = prim->height;
    if (prim->type == PrimitiveType::Text && (primW <= 0.0f || primH <= 0.0f)) {
      TextMetrics metrics = measure_text(prim->textBlock, prim->textStyle, frame, themeId);
      if (primW <= 0.0f) {
        primW = metrics.width;
      }
      if (primH <= 0.0f) {
        primH = metrics.height;
      }
    }
    float extentW = prim->offsetX + primW;
    float extentH = prim->offsetY + primH;
    outW = std::max(outW, extentW);
    outH = std::max(outH, extentH);
  }
}

static bool has_cached_node(NodeId id, LayoutOutput const* cachedOutput, std::span<uint32_t const> cachedGenerations,
                            bool cacheEnabled) {
  if (!cacheEnabled || !cachedOutput || !id.isValid() || id.index >= cachedGenerations.size()) {
    return false;
  }
  if (cachedGenerations[id.index] != id.generation) {
    return false;
  }
  return cachedOutput->get(id) != nullptr;
}

static bool compute_subtree_dirty(Frame const& frame, NodeId id,
                                  std::vector<uint8_t>& explicitDirty,
                                  std::vector<int8_t>& subtreeDirtyState,
                                  LayoutOutput const* cachedOutput,
                                  std::span<uint32_t const> cachedGenerations,
                                  bool cacheEnabled) {
  if (!id.isValid() || id.index >= subtreeDirtyState.size()) {
    return false;
  }

  if (subtreeDirtyState[id.index] >= 0) {
    return subtreeDirtyState[id.index] != 0;
  }

  Node const* node = frame.getNode(id);
  if (!node) {
    subtreeDirtyState[id.index] = 0;
    return false;
  }

  bool selfDirty = anyDirty(frame.nodeDirtyFlags(id), LayoutDirtyMask) ||
                   !has_cached_node(id, cachedOutput, cachedGenerations, cacheEnabled);
  explicitDirty[id.index] = selfDirty ? 1u : 0u;

  bool subtreeDirty = selfDirty;
  for (NodeId child : node->children) {
    subtreeDirty |= compute_subtree_dirty(frame, child, explicitDirty, subtreeDirtyState,
                                          cachedOutput, cachedGenerations, cacheEnabled);
  }

  subtreeDirtyState[id.index] = subtreeDirty ? 1 : 0;
  return subtreeDirty;
}

static LayoutMeasureResult measure_node(Frame const& frame, NodeId id,
                                  std::vector<LayoutMeasureResult>& measured,
                                  std::vector<uint8_t>& state,
                                  std::span<int8_t const> subtreeDirtyState,
                                  LayoutOutput const* cachedOutput,
                                  std::span<uint32_t const> cachedGenerations,
                                  bool cacheEnabled) {
  if (!id.isValid() || id.index >= measured.size()) {
    return LayoutMeasureResult{};
  }

  if (state[id.index] == 2) {
    return measured[id.index];
  }
  if (state[id.index] == 1) {
    return LayoutMeasureResult{};
  }

  if (id.index < subtreeDirtyState.size() && subtreeDirtyState[id.index] == 0 &&
      has_cached_node(id, cachedOutput, cachedGenerations, cacheEnabled)) {
    LayoutOut const* cached = cachedOutput->get(id);
    if (cached) {
      LayoutMeasureResult cachedMeasure;
      cachedMeasure.width = cached->absW;
      cachedMeasure.height = cached->absH;
      cachedMeasure.contentW = cached->contentW;
      cachedMeasure.contentH = cached->contentH;
      measured[id.index] = cachedMeasure;
      state[id.index] = 2;
      return cachedMeasure;
    }
  }

  state[id.index] = 1;
  Node const* node = frame.getNode(id);
  if (!node) {
    state[id.index] = 2;
    return LayoutMeasureResult{};
  }

  float contentW = 0.0f;
  float contentH = 0.0f;

  switch (node->layout) {
    case LayoutType::None: {
      for (NodeId child : node->children) {
        measure_node(frame, child, measured, state, subtreeDirtyState,
                     cachedOutput, cachedGenerations, cacheEnabled);
      }
      float primW = 0.0f;
      float primH = 0.0f;
      primitive_extents(frame, *node, primW, primH);
      contentW = primW;
      contentH = primH;
      break;
    }
    case LayoutType::Overlay: {
      float maxW = 0.0f;
      float maxH = 0.0f;
      for (NodeId child : node->children) {
        LayoutMeasureResult childMeasure = measure_node(frame, child, measured, state, subtreeDirtyState,
                                                  cachedOutput, cachedGenerations, cacheEnabled);
        maxW = std::max(maxW, childMeasure.width);
        maxH = std::max(maxH, childMeasure.height);
      }
      contentW = maxW + node->padding.horizontal();
      contentH = maxH + node->padding.vertical();
      break;
    }
    case LayoutType::VerticalStack: {
      float totalH = 0.0f;
      float maxW = 0.0f;
      bool first = true;
      for (NodeId child : node->children) {
        LayoutMeasureResult childMeasure = measure_node(frame, child, measured, state, subtreeDirtyState,
                                                  cachedOutput, cachedGenerations, cacheEnabled);
        if (!first) {
          totalH += node->gap;
        }
        totalH += childMeasure.height;
        maxW = std::max(maxW, childMeasure.width);
        first = false;
      }
      contentW = maxW + node->padding.horizontal();
      contentH = totalH + node->padding.vertical();
      break;
    }
    case LayoutType::HorizontalStack: {
      float totalW = 0.0f;
      float maxH = 0.0f;
      bool first = true;
      for (NodeId child : node->children) {
        LayoutMeasureResult childMeasure = measure_node(frame, child, measured, state, subtreeDirtyState,
                                                  cachedOutput, cachedGenerations, cacheEnabled);
        if (!first) {
          totalW += node->gap;
        }
        totalW += childMeasure.width;
        maxH = std::max(maxH, childMeasure.height);
        first = false;
      }
      contentW = totalW + node->padding.horizontal();
      contentH = maxH + node->padding.vertical();
      break;
    }
  }

  if (node->layout != LayoutType::None) {
    float primW = 0.0f;
    float primH = 0.0f;
    primitive_extents(frame, *node, primW, primH);
    contentW = std::max(contentW, primW);
    contentH = std::max(contentH, primH);
  }

  float preferredW = resolve_preferred(contentW, node->sizeHint.width);
  float preferredH = resolve_preferred(contentH, node->sizeHint.height);

  LayoutMeasureResult result;
  result.width = clamp_axis(preferredW, node->sizeHint.width);
  result.height = clamp_axis(preferredH, node->sizeHint.height);
  result.contentW = contentW;
  result.contentH = contentH;

  measured[id.index] = result;
  state[id.index] = 2;
  return result;
}

struct ClipRectF {
  float x0 = 0.0f;
  float y0 = 0.0f;
  float x1 = 0.0f;
  float y1 = 0.0f;
  bool enabled = false;
};

static ClipRectF intersect_clip(ClipRectF const& a, ClipRectF const& b) {
  if (!a.enabled) {
    return b;
  }
  if (!b.enabled) {
    return a;
  }
  ClipRectF out;
  out.enabled = true;
  out.x0 = std::max(a.x0, b.x0);
  out.y0 = std::max(a.y0, b.y0);
  out.x1 = std::min(a.x1, b.x1);
  out.y1 = std::min(a.y1, b.y1);
  if (out.x1 < out.x0 || out.y1 < out.y0) {
    out.x0 = out.y0 = out.x1 = out.y1 = 0.0f;
  }
  return out;
}

static ClipRectF make_clip(float x, float y, float w, float h) {
  ClipRectF clip;
  clip.enabled = true;
  clip.x0 = x;
  clip.y0 = y;
  clip.x1 = x + w;
  clip.y1 = y + h;
  return clip;
}

static float clamp_scroll(float value, float maxScroll) {
  if (value < 0.0f) {
    return 0.0f;
  }
  if (value > maxScroll) {
    return maxScroll;
  }
  return value;
}

static void shift_subtree(Frame const& frame, NodeId id, LayoutOutput& output, float dx, float dy) {
  LayoutOut* out = output.get(id);
  if (!out) {
    return;
  }
  out->absX -= dx;
  out->absY -= dy;
  Node const* node = frame.getNode(id);
  if (!node) {
    return;
  }
  for (NodeId child : node->children) {
    if (!child.isValid()) {
      continue;
    }
    shift_subtree(frame, child, output, dx, dy);
  }
}

static void arrange_node(Frame const& frame, NodeId id,
                         std::vector<LayoutMeasureResult> const& measured,
                         LayoutOutput& output,
                         std::span<int8_t const> subtreeDirtyState,
                         std::span<uint8_t const> explicitDirty,
                         LayoutOutput const* cachedOutput,
                         std::span<uint32_t const> cachedGenerations,
                         bool cacheEnabled,
                         float parentX, float parentY,
                         float allocatedW, float allocatedH,
                         ClipRectF const& parentClip,
                         bool parentVisible,
                         ThemeId parentTheme,
                         bool forceRecompute,
                         uint32_t& orderCounter,
                         uint32_t& layoutVisits) {
  Node const* node = frame.getNode(id);
  if (!node) {
    return;
  }

  LayoutOut* out = output.get(id);
  if (!out) {
    return;
  }

  bool subtreeDirty = id.index < subtreeDirtyState.size() && subtreeDirtyState[id.index] != 0;
  if (!forceRecompute && !subtreeDirty &&
      has_cached_node(id, cachedOutput, cachedGenerations, cacheEnabled)) {
    return;
  }
  layoutVisits++;

  LayoutOut previous = *out;
  bool hadCachedOutput = has_cached_node(id, cachedOutput, cachedGenerations, cacheEnabled);

  float absX = parentX + node->localX;
  float absY = parentY + node->localY;
  float absW = clamp_axis(allocatedW, node->sizeHint.width);
  float absH = clamp_axis(allocatedH, node->sizeHint.height);

  bool visible = parentVisible && node->visible;

  ThemeId resolvedTheme = node->theme == DefaultThemeId ? parentTheme : node->theme;

  ClipRectF nodeClip;
  if (node->clipChildren) {
    nodeClip = make_clip(absX, absY, absW, absH);
  }
  ClipRectF effectiveClip = intersect_clip(parentClip, nodeClip);

  out->absX = absX;
  out->absY = absY;
  out->absW = absW;
  out->absH = absH;
  out->visible = visible;
  out->clipEnabled = effectiveClip.enabled;
  out->clipX0 = effectiveClip.x0;
  out->clipY0 = effectiveClip.y0;
  out->clipX1 = effectiveClip.x1;
  out->clipY1 = effectiveClip.y1;
  out->theme = resolvedTheme;
  out->localOrder = orderCounter++;

  bool contextChanged = !hadCachedOutput ||
                        previous.absX != out->absX || previous.absY != out->absY ||
                        previous.absW != out->absW || previous.absH != out->absH ||
                        previous.visible != out->visible ||
                        previous.clipEnabled != out->clipEnabled ||
                        previous.clipX0 != out->clipX0 || previous.clipY0 != out->clipY0 ||
                        previous.clipX1 != out->clipX1 || previous.clipY1 != out->clipY1 ||
                        previous.theme != out->theme;

  bool selfExplicitDirty = id.index < explicitDirty.size() && explicitDirty[id.index] != 0;
  bool layoutCouplesSiblings = node->layout == LayoutType::VerticalStack ||
                               node->layout == LayoutType::HorizontalStack;
  bool forceChildren = forceRecompute || contextChanged || selfExplicitDirty ||
                       layoutCouplesSiblings || node->isViewport;

  if (!visible) {
    return;
  }

  float innerX = absX + node->padding.left;
  float innerY = absY + node->padding.top;
  float innerW = std::max(0.0f, absW - node->padding.horizontal());
  float innerH = std::max(0.0f, absH - node->padding.vertical());

  float contentW = 0.0f;
  float contentH = 0.0f;
  float scrollX = 0.0f;
  float scrollY = 0.0f;

  if (node->layout == LayoutType::None) {
    for (NodeId child : node->children) {
      if (!child.isValid() || child.index >= measured.size()) {
        continue;
      }
      LayoutMeasureResult childMeasure = measured[child.index];
      arrange_node(frame, child, measured, output,
                   subtreeDirtyState, explicitDirty, cachedOutput, cachedGenerations, cacheEnabled,
                   absX, absY,
                   childMeasure.width, childMeasure.height,
                   effectiveClip, visible, resolvedTheme, forceChildren, orderCounter, layoutVisits);
    }
  } else if (node->layout == LayoutType::Overlay) {
    for (NodeId child : node->children) {
      if (!child.isValid() || child.index >= measured.size()) {
        continue;
      }
      LayoutMeasureResult childMeasure = measured[child.index];
      arrange_node(frame, child, measured, output,
                   subtreeDirtyState, explicitDirty, cachedOutput, cachedGenerations, cacheEnabled,
                   innerX, innerY,
                   childMeasure.width, childMeasure.height,
                   effectiveClip, visible, resolvedTheme, forceChildren, orderCounter, layoutVisits);
      LayoutOut const* childOut = output.get(child);
      if (childOut) {
        contentW = std::max(contentW, childOut->absX + childOut->absW - innerX);
        contentH = std::max(contentH, childOut->absY + childOut->absH - innerY);
      }
    }
  } else {
    bool vertical = node->layout == LayoutType::VerticalStack;
    size_t count = node->children.size();

    float totalPrimary = 0.0f;
    float totalStretch = 0.0f;

    for (size_t i = 0; i < count; ++i) {
      NodeId childId = node->children[i];
      if (!childId.isValid() || childId.index >= measured.size()) {
        continue;
      }
      Node const* childNode = frame.getNode(childId);
      if (!childNode) {
        continue;
      }
      LayoutMeasureResult childMeasure = measured[childId.index];

      SizeAxis const& primaryAxis = vertical ? childNode->sizeHint.height : childNode->sizeHint.width;
      SizeAxis const& crossAxis = vertical ? childNode->sizeHint.width : childNode->sizeHint.height;

      float basePrimary = resolve_preferred(vertical ? childMeasure.height : childMeasure.width, primaryAxis);
      basePrimary = clamp_axis(basePrimary, primaryAxis);

      totalPrimary += basePrimary;
      totalStretch += primaryAxis.stretch;
    }

    float totalGap = count > 1 ? node->gap * static_cast<float>(count - 1) : 0.0f;
    float availablePrimary = vertical ? innerH : innerW;
    float extraPrimary = 0.0f;
    if (availablePrimary > totalPrimary + totalGap && totalStretch > 0.0f) {
      extraPrimary = availablePrimary - totalPrimary - totalGap;
    }

    float cursor = vertical ? innerY : innerX;
    for (size_t i = 0; i < count; ++i) {
      NodeId childId = node->children[i];
      if (!childId.isValid() || childId.index >= measured.size()) {
        continue;
      }
      Node const* childNode = frame.getNode(childId);
      if (!childNode) {
        continue;
      }

      LayoutMeasureResult childMeasure = measured[childId.index];

      SizeAxis const& primaryAxis = vertical ? childNode->sizeHint.height : childNode->sizeHint.width;
      SizeAxis const& crossAxis = vertical ? childNode->sizeHint.width : childNode->sizeHint.height;

      float primary = resolve_preferred(vertical ? childMeasure.height : childMeasure.width, primaryAxis);
      primary = clamp_axis(primary, primaryAxis);
      float minPrimary = primaryAxis.min.value_or(0.0f);
      if (extraPrimary > 0.0f && primaryAxis.stretch > 0.0f) {
        primary += extraPrimary * (primaryAxis.stretch / totalStretch);
      }
      primary = std::max(primary, minPrimary);

      float cross = resolve_preferred(vertical ? childMeasure.width : childMeasure.height, crossAxis);
      if (!crossAxis.preferred.has_value()) {
        cross = vertical ? innerW : innerH;
      }
      cross = clamp_axis(cross, crossAxis);

      float childX = vertical ? innerX : cursor;
      float childY = vertical ? cursor : innerY;

      cursor += primary + node->gap;
      arrange_node(frame, childId, measured, output,
                   subtreeDirtyState, explicitDirty, cachedOutput, cachedGenerations, cacheEnabled,
                   childX, childY,
                   vertical ? cross : primary,
                   vertical ? primary : cross,
                   effectiveClip, visible, resolvedTheme, forceChildren, orderCounter, layoutVisits);

      LayoutOut const* childOut = output.get(childId);
      if (childOut) {
        contentW = std::max(contentW, childOut->absX + childOut->absW - innerX);
        contentH = std::max(contentH, childOut->absY + childOut->absH - innerY);
      }
    }
  }

  if (node->layout == LayoutType::None) {
    contentW = measured[id.index].contentW;
    contentH = measured[id.index].contentH;
  }

  if (node->isViewport) {
    float maxScrollX = std::max(0.0f, contentW - innerW);
    float maxScrollY = std::max(0.0f, contentH - innerH);
    scrollX = clamp_scroll(node->scrollX, maxScrollX);
    scrollY = clamp_scroll(node->scrollY, maxScrollY);
  }

  out->contentW = contentW;
  out->contentH = contentH;

  if (node->isViewport && (scrollX != 0.0f || scrollY != 0.0f)) {
    for (NodeId child : node->children) {
      if (!child.isValid()) {
        continue;
      }
      shift_subtree(frame, child, output, scrollX, scrollY);
    }
  }
}

static void assign_local_order(Frame const& frame, NodeId id, LayoutOutput& output, uint32_t& orderCounter) {
  LayoutOut* out = output.get(id);
  if (!out) {
    return;
  }
  out->localOrder = orderCounter++;

  Node const* node = frame.getNode(id);
  if (!node) {
    return;
  }
  for (NodeId child : node->children) {
    if (!child.isValid()) {
      continue;
    }
    assign_local_order(frame, child, output, orderCounter);
  }
}

static void capture_generations(Frame const& frame, NodeId id, std::vector<uint32_t>& generations) {
  if (!id.isValid() || id.index >= generations.size()) {
    return;
  }
  generations[id.index] = id.generation;

  Node const* node = frame.getNode(id);
  if (!node) {
    return;
  }
  for (NodeId child : node->children) {
    if (!child.isValid()) {
      continue;
    }
    capture_generations(frame, child, generations);
  }
}

LayoutOut const* LayoutOutput::get(NodeId id) const {
  if (!id.isValid() || id.index >= nodes.size()) {
    return nullptr;
  }
  return &nodes[id.index];
}

LayoutOut* LayoutOutput::get(NodeId id) {
  if (!id.isValid() || id.index >= nodes.size()) {
    return nullptr;
  }
  return &nodes[id.index];
}

void LayoutEngine::layout(Frame const& frame, LayoutOutput& output, LayoutOptions const& options) {
  size_t nodeCount = frame.nodeCount();
  output.nodes.resize(nodeCount);

  auto resizeAndFill = [nodeCount](auto& buffer, auto value) {
    buffer.resize(nodeCount);
    std::fill(buffer.begin(), buffer.end(), value);
  };

  resizeAndFill(explicitDirtyScratch_, static_cast<uint8_t>(0u));
  resizeAndFill(subtreeDirtyStateScratch_, static_cast<int8_t>(-1));
  resizeAndFill(measuredScratch_, LayoutMeasureResult{});
  resizeAndFill(measureStateScratch_, static_cast<uint8_t>(0u));

  bool cacheEnabled = hasCachedLayout_ &&
                      cachedOutput_.nodes.size() == nodeCount &&
                      cachedGenerations_.size() == nodeCount;
  bool optionsChanged = !cacheEnabled ||
                        options.rootWidth != cachedOptions_.rootWidth ||
                        options.rootHeight != cachedOptions_.rootHeight;
  bool cacheEnabledThisRun = cacheEnabled && !optionsChanged;

  if (cacheEnabledThisRun) {
    output.nodes = cachedOutput_.nodes;
  } else {
    std::fill(output.nodes.begin(), output.nodes.end(), LayoutOut{});
  }

  for (NodeId root : frame.roots()) {
    if (!root.isValid()) {
      continue;
    }
    compute_subtree_dirty(frame, root, explicitDirtyScratch_, subtreeDirtyStateScratch_,
                          &cachedOutput_, cachedGenerations_, cacheEnabledThisRun);
  }

  for (NodeId root : frame.roots()) {
    if (!root.isValid()) {
      continue;
    }
    measure_node(frame, root, measuredScratch_, measureStateScratch_, subtreeDirtyStateScratch_,
                 &cachedOutput_, cachedGenerations_, cacheEnabledThisRun);
  }

  ClipRectF noClip;
  ThemeId rootTheme = DefaultThemeId;
  uint32_t arrangeCounter = 0;
  uint32_t layoutVisitsThisRun = 0;

  for (NodeId root : frame.roots()) {
    Node const* node = frame.getNode(root);
    if (!node || root.index >= measuredScratch_.size()) {
      continue;
    }

    LayoutMeasureResult rootMeasure = measuredScratch_[root.index];
    float rootW = options.rootWidth > 0.0f ? options.rootWidth : rootMeasure.width;
    float rootH = options.rootHeight > 0.0f ? options.rootHeight : rootMeasure.height;

    arrange_node(frame, root, measuredScratch_, output,
                 subtreeDirtyStateScratch_, explicitDirtyScratch_,
                 &cachedOutput_, cachedGenerations_, cacheEnabledThisRun,
                 0.0f, 0.0f,
                 rootW, rootH,
                 noClip, true, rootTheme, optionsChanged, arrangeCounter, layoutVisitsThisRun);
  }

  uint32_t orderCounter = 0;
  for (NodeId root : frame.roots()) {
    if (!root.isValid()) {
      continue;
    }
    assign_local_order(frame, root, output, orderCounter);
  }

  cachedOutput_ = output;
  cachedGenerations_.assign(nodeCount, 0u);
  for (NodeId root : frame.roots()) {
    if (!root.isValid()) {
      continue;
    }
    capture_generations(frame, root, cachedGenerations_);
  }
  cachedOptions_ = options;
  hasCachedLayout_ = true;
  diagnostics_.lastLayoutVisits = layoutVisitsThisRun;
  diagnostics_.totalLayoutVisits += layoutVisitsThisRun;
}

RoundedRect roundRect(float x, float y, float w, float h) {
  return roundRect(x, y, x + w, y + h, true);
}

RoundedRect roundRect(float x0, float y0, float x1, float y1, bool endpoints) {
  if (!endpoints) {
    return RoundedRect{static_cast<int>(std::lround(x0)), static_cast<int>(std::lround(y0)),
                       static_cast<int>(std::lround(x1)), static_cast<int>(std::lround(y1))};
  }
  int rx0 = static_cast<int>(std::lround(x0));
  int ry0 = static_cast<int>(std::lround(y0));
  int rx1 = static_cast<int>(std::lround(x1));
  int ry1 = static_cast<int>(std::lround(y1));
  return RoundedRect{rx0, ry0, rx1, ry1};
}

} // namespace PrimeFrame
