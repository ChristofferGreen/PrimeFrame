#include "PrimeFrame/Flatten.h"
#include "PrimeFrame/Frame.h"
#include "PrimeFrame/Layout.h"

#include "PrimeManifest/renderer/Optimizer2D.hpp"
#include "PrimeManifest/renderer/Renderer2D.hpp"
#include "PrimeManifest/text/FontRegistry.hpp"
#include "PrimeManifest/text/TextBake.hpp"
#include "PrimeManifest/text/Typography.hpp"
#include "PrimeManifest/util/BitmapFont.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <span>
#include <string>
#include <string_view>
#include <vector>

using namespace PrimeFrame;

namespace {
uint8_t to_u8(float value) {
  float clamped = std::clamp(value, 0.0f, 1.0f);
  return static_cast<uint8_t>(std::lround(clamped * 255.0f));
}

uint32_t pack_color(PrimeFrame::Color const& color, float opacity) {
  float alpha = color.a * opacity;
  PrimeManifest::Color pmColor{to_u8(color.r), to_u8(color.g), to_u8(color.b), to_u8(alpha)};
  return PrimeManifest::PackRGBA8(pmColor);
}

uint8_t palette_index(PrimeManifest::RenderBatch& batch, uint32_t color) {
  if (!batch.palette.enabled) {
    batch.palette.enabled = true;
    batch.palette.size = 0;
    batch.palette.colorRGBA8.fill(0u);
  }
  for (uint16_t i = 0; i < batch.palette.size; ++i) {
    if (batch.palette.colorRGBA8[i] == color) {
      return static_cast<uint8_t>(i);
    }
  }
  if (batch.palette.size >= batch.palette.colorRGBA8.size()) {
    return 0;
  }
  uint8_t idx = static_cast<uint8_t>(batch.palette.size++);
  batch.palette.colorRGBA8[idx] = color;
  return idx;
}

void add_clear(PrimeManifest::RenderBatch& batch, uint32_t color) {
  uint32_t idx = static_cast<uint32_t>(batch.clear.colorIndex.size());
  batch.clear.colorIndex.push_back(palette_index(batch, color));
  batch.commands.push_back(PrimeManifest::RenderCommand{PrimeManifest::CommandType::Clear, idx});
}

void add_rect(PrimeManifest::RenderBatch& batch, DrawCommand const& cmd, float radiusPx) {
  uint32_t idx = static_cast<uint32_t>(batch.rects.x0.size());
  batch.rects.x0.push_back(cmd.x0);
  batch.rects.y0.push_back(cmd.y0);
  batch.rects.x1.push_back(cmd.x1);
  batch.rects.y1.push_back(cmd.y1);

  uint32_t color = pack_color(cmd.rectStyle.fill, cmd.rectStyle.opacity);
  uint8_t colorIndex = palette_index(batch, color);
  batch.rects.colorIndex.push_back(colorIndex);
  float clamped = std::clamp(radiusPx, 0.0f, 255.0f);
  uint16_t radiusQ8_8 = static_cast<uint16_t>(std::lround(clamped * 256.0f));
  batch.rects.radiusQ8_8.push_back(radiusQ8_8);
  batch.rects.rotationQ8_8.push_back(0);
  batch.rects.zQ8_8.push_back(0);
  batch.rects.opacity.push_back(255);

  uint8_t flags = 0;
  if (cmd.clipEnabled) {
    flags |= PrimeManifest::RectFlagClip;
  }
  batch.rects.flags.push_back(flags);
  batch.rects.gradientColor1Index.push_back(colorIndex);
  batch.rects.gradientDirX.push_back(0);
  batch.rects.gradientDirY.push_back(0);

  if (cmd.clipEnabled) {
    batch.rects.clipX0.push_back(cmd.clip.x0);
    batch.rects.clipY0.push_back(cmd.clip.y0);
    batch.rects.clipX1.push_back(cmd.clip.x1);
    batch.rects.clipY1.push_back(cmd.clip.y1);
  } else {
    batch.rects.clipX0.push_back(0);
    batch.rects.clipY0.push_back(0);
    batch.rects.clipX1.push_back(0);
    batch.rects.clipY1.push_back(0);
  }

  batch.commands.push_back(PrimeManifest::RenderCommand{PrimeManifest::CommandType::Rect, idx});
}

void add_rect_raw(PrimeManifest::RenderBatch& batch,
                  int32_t x0,
                  int32_t y0,
                  int32_t x1,
                  int32_t y1,
                  uint8_t colorIndex) {
  uint32_t idx = static_cast<uint32_t>(batch.rects.x0.size());
  batch.rects.x0.push_back(static_cast<int16_t>(x0));
  batch.rects.y0.push_back(static_cast<int16_t>(y0));
  batch.rects.x1.push_back(static_cast<int16_t>(x1));
  batch.rects.y1.push_back(static_cast<int16_t>(y1));
  batch.rects.colorIndex.push_back(colorIndex);
  batch.rects.radiusQ8_8.push_back(0);
  batch.rects.rotationQ8_8.push_back(0);
  batch.rects.zQ8_8.push_back(0);
  batch.rects.opacity.push_back(255);
  batch.rects.flags.push_back(0);
  batch.rects.gradientColor1Index.push_back(colorIndex);
  batch.rects.gradientDirX.push_back(0);
  batch.rects.gradientDirY.push_back(0);
  batch.rects.clipX0.push_back(0);
  batch.rects.clipY0.push_back(0);
  batch.rects.clipX1.push_back(0);
  batch.rects.clipY1.push_back(0);
  batch.commands.push_back(PrimeManifest::RenderCommand{PrimeManifest::CommandType::Rect, idx});
}

struct ClipRect {
  int32_t x0 = 0;
  int32_t y0 = 0;
  int32_t x1 = 0;
  int32_t y1 = 0;
  bool enabled = false;
};

ClipRect make_clip(float x, float y, float w, float h) {
  ClipRect clip;
  clip.x0 = static_cast<int32_t>(std::lround(x));
  clip.y0 = static_cast<int32_t>(std::lround(y));
  clip.x1 = static_cast<int32_t>(std::lround(x + w));
  clip.y1 = static_cast<int32_t>(std::lround(y + h));
  clip.enabled = true;
  return clip;
}

void apply_text_clip(PrimeManifest::RenderBatch& batch, uint32_t textIndex, ClipRect clip) {
  if (!clip.enabled) {
    return;
  }
  if (textIndex >= batch.text.flags.size()) {
    return;
  }
  batch.text.flags[textIndex] |= PrimeManifest::TextFlagClip;
  batch.text.clipX0[textIndex] = static_cast<int16_t>(clip.x0);
  batch.text.clipY0[textIndex] = static_cast<int16_t>(clip.y0);
  batch.text.clipX1[textIndex] = static_cast<int16_t>(clip.x1);
  batch.text.clipY1[textIndex] = static_cast<int16_t>(clip.y1);
}

void add_bitmap_text(PrimeManifest::RenderBatch& batch,
                     std::string_view text,
                     int32_t x,
                     int32_t y,
                     float sizePixels,
                     uint8_t colorIndex,
                     ClipRect clip) {
  if (text.empty()) return;
  float scale = sizePixels / static_cast<float>(PrimeManifest::UiFontHeight);
  int pixel = std::max(1, static_cast<int>(std::lround(scale)));
  int advance = static_cast<int>(std::lround(static_cast<float>(PrimeManifest::UiFontAdvance) * scale));

  int penX = x;
  for (char c : text) {
    if (c == '\n') {
      penX = x;
      y += static_cast<int32_t>(std::lround(static_cast<float>(PrimeManifest::UiFontHeight + 2) * scale));
      continue;
    }
    for (int py = 0; py < PrimeManifest::UiFontHeight; ++py) {
      for (int px = 0; px < PrimeManifest::UiFontWidth; ++px) {
        if (!PrimeManifest::UiFontPixel(c, px, py)) continue;
        int32_t x0 = penX + px * pixel;
        int32_t y0 = y + py * pixel;
        int32_t x1 = x0 + pixel;
        int32_t y1 = y0 + pixel;
        if (clip.enabled) {
          if (x1 <= clip.x0 || x0 >= clip.x1 || y1 <= clip.y0 || y0 >= clip.y1) {
            continue;
          }
        }
        add_rect_raw(batch, x0, y0, x1, y1, colorIndex);
      }
    }
    penX += advance;
  }
}

bool write_ppm(std::string const& path, PrimeManifest::RenderTarget const& target) {
  if (target.width == 0 || target.height == 0 || target.data.empty()) {
    return false;
  }

  std::ofstream out(path, std::ios::binary);
  if (!out) {
    return false;
  }

  out << "P6\n" << target.width << " " << target.height << "\n255\n";
  for (uint32_t y = 0; y < target.height; ++y) {
    auto row = target.data.subspan(static_cast<size_t>(y) * target.width * 4, target.width * 4);
    for (uint32_t x = 0; x < target.width; ++x) {
      size_t idx = static_cast<size_t>(x) * 4;
      out.put(static_cast<char>(row[idx + 0]));
      out.put(static_cast<char>(row[idx + 1]));
      out.put(static_cast<char>(row[idx + 2]));
    }
  }
  return true;
}

enum ColorId : ColorToken {
  ColorBackground = 0,
  ColorTopbar,
  ColorStatusbar,
  ColorSidebar,
  ColorContent,
  ColorPanel,
  ColorPanelAlt,
  ColorPanelStrong,
  ColorAccent,
  ColorSelection,
  ColorScrollTrack,
  ColorScrollThumb,
  ColorDivider,
  ColorTextBright,
  ColorTextMuted,
  ColorCount
};

enum RectId : RectStyleToken {
  RectBackground = 0,
  RectTopbar,
  RectStatusbar,
  RectSidebar,
  RectContent,
  RectInspector,
  RectPanel,
  RectPanelAlt,
  RectPanelStrong,
  RectAccent,
  RectSelection,
  RectScrollTrack,
  RectScrollThumb,
  RectDivider,
  RectCount
};

Primitive make_rect(RectStyleToken token) {
  Primitive prim;
  prim.type = PrimitiveType::Rect;
  prim.rect.token = token;
  return prim;
}

NodeId add_rect_node(Frame& frame, NodeId parent, float x, float y, float w, float h,
                     Primitive const& prim) {
  NodeId nodeId = frame.createNode();
  Node* node = frame.getNode(nodeId);
  node->localX = x;
  node->localY = y;
  node->sizeHint.width.preferred = w;
  node->sizeHint.height.preferred = h;
  PrimitiveId pid = frame.addPrimitive(prim);
  node->primitives.push_back(pid);
  frame.addChild(parent, nodeId);
  return nodeId;
}

} // namespace

int main(int argc, char** argv) {
  std::string outPath = argc > 1 ? argv[1] : "primeframe_ui.ppm";

  constexpr float kWidth = 1100.0f;
  constexpr float kHeight = 700.0f;
  constexpr float topbarH = 56.0f;
  constexpr float statusH = 24.0f;
  constexpr float sidebarW = 240.0f;
  constexpr float inspectorW = 260.0f;
  constexpr float contentX = sidebarW;
  constexpr float contentY = topbarH;
  constexpr float contentW = kWidth - sidebarW - inspectorW;
  constexpr float contentH = kHeight - topbarH - statusH;

  Frame frame;
  Theme* defaultTheme = frame.getTheme(DefaultThemeId);
  if (defaultTheme) {
    defaultTheme->name = "Default";
    defaultTheme->palette = {
        Color{0.07f, 0.09f, 0.13f, 1.0f}, // Background
        Color{0.12f, 0.15f, 0.22f, 1.0f}, // Topbar
        Color{0.10f, 0.12f, 0.18f, 1.0f}, // Statusbar
        Color{0.11f, 0.13f, 0.19f, 1.0f}, // Sidebar/Inspector
        Color{0.13f, 0.16f, 0.22f, 1.0f}, // Content
        Color{0.16f, 0.19f, 0.26f, 1.0f}, // Panel
        Color{0.18f, 0.21f, 0.30f, 1.0f}, // Panel Alt
        Color{0.22f, 0.26f, 0.36f, 1.0f}, // Panel Strong
        Color{0.35f, 0.64f, 1.0f, 1.0f},  // Accent
        Color{0.25f, 0.38f, 0.60f, 1.0f}, // Selection
        Color{0.10f, 0.12f, 0.16f, 1.0f}, // Scroll Track
        Color{0.24f, 0.28f, 0.39f, 1.0f}, // Scroll Thumb
        Color{0.08f, 0.10f, 0.15f, 1.0f}, // Divider
        Color{0.925f, 0.937f, 0.957f, 1.0f}, // Text Bright
        Color{0.588f, 0.620f, 0.667f, 1.0f}  // Text Muted
    };
    defaultTheme->rectStyles = {
        RectStyle{ColorBackground, 1.0f},
        RectStyle{ColorTopbar, 1.0f},
        RectStyle{ColorStatusbar, 1.0f},
        RectStyle{ColorSidebar, 1.0f},
        RectStyle{ColorContent, 1.0f},
        RectStyle{ColorSidebar, 1.0f},
        RectStyle{ColorPanel, 1.0f},
        RectStyle{ColorPanelAlt, 1.0f},
        RectStyle{ColorPanelStrong, 1.0f},
        RectStyle{ColorAccent, 1.0f},
        RectStyle{ColorSelection, 0.55f},
        RectStyle{ColorScrollTrack, 1.0f},
        RectStyle{ColorScrollThumb, 1.0f},
        RectStyle{ColorDivider, 1.0f}
    };
    TextStyle baseText;
    baseText.size = 14.0f;
    baseText.weight = 500.0f;
    baseText.lineHeight = 18.0f;
    baseText.color = ColorTextBright;
    defaultTheme->textStyles = {baseText};
  }
  NodeId root = frame.createNode();
  frame.addRoot(root);
  Node* rootNode = frame.getNode(root);
  rootNode->layout = LayoutType::None;
  rootNode->sizeHint.width.preferred = kWidth;
  rootNode->sizeHint.height.preferred = kHeight;

  Primitive background = make_rect(RectBackground);
  Primitive topbar = make_rect(RectTopbar);
  Primitive statusbar = make_rect(RectStatusbar);
  Primitive sidebar = make_rect(RectSidebar);
  Primitive content = make_rect(RectContent);
  Primitive inspector = make_rect(RectInspector);
  Primitive panel = make_rect(RectPanel);
  Primitive panelAlt = make_rect(RectPanelAlt);
  Primitive panelStrong = make_rect(RectPanelStrong);
  Primitive accentBlue = make_rect(RectAccent);
  Primitive selection = make_rect(RectSelection);
  Primitive scrollTrack = make_rect(RectScrollTrack);
  Primitive scrollThumb = make_rect(RectScrollThumb);
  Primitive divider = make_rect(RectDivider);

  rootNode->primitives.push_back(frame.addPrimitive(background));

  NodeId topbarNode = add_rect_node(frame, root, 0.0f, 0.0f, kWidth, topbarH, topbar);
  NodeId sidebarNode = add_rect_node(frame, root, 0.0f, topbarH, sidebarW, contentH, sidebar);
  NodeId contentNode = add_rect_node(frame, root, contentX, contentY, contentW, contentH, content);
  NodeId inspectorNode = add_rect_node(frame, root, kWidth - inspectorW, topbarH, inspectorW, contentH, inspector);
  add_rect_node(frame, root, 0.0f, kHeight - statusH, kWidth, statusH, statusbar);
  add_rect_node(frame, root, 0.0f, topbarH, kWidth, 1.0f, divider);
  add_rect_node(frame, root, sidebarW - 1.0f, topbarH, 1.0f, contentH, divider);
  add_rect_node(frame, root, kWidth - inspectorW, topbarH, 1.0f, contentH, divider);
  add_rect_node(frame, root, 0.0f, kHeight - statusH, kWidth, 1.0f, divider);

  add_rect_node(frame, topbarNode, 232.0f, 12.0f, 1.0f, 32.0f, divider);
  add_rect_node(frame, topbarNode, 248.0f, 12.0f, 360.0f, 32.0f, panel);
  add_rect_node(frame, topbarNode, kWidth - 220.0f, 12.0f, 88.0f, 32.0f, accentBlue);
  add_rect_node(frame, topbarNode, kWidth - 120.0f, 12.0f, 88.0f, 32.0f, panel);

  NodeId treePanel = add_rect_node(frame, sidebarNode, 12.0f, 44.0f, sidebarW - 24.0f, contentH - 64.0f, panel);
  add_rect_node(frame, sidebarNode, 12.0f, 12.0f, sidebarW - 24.0f, 20.0f, panelStrong);
  add_rect_node(frame, sidebarNode, 12.0f, 12.0f, 3.0f, 20.0f, accentBlue);

  float rowY = 36.0f;
  float rowH = 22.0f;
  float rowStep = rowH;
  float rowW = (sidebarW - 24.0f) - 20.0f;
  int indentLevels[] = {0, 1, 2, 2, 2, 1, 2, 2, 2, 3, 3};
  bool hasChildren[] = {true, true, false, false, false, true, false, true, true, false, false};
  bool expanded[] = {true, true, false, false, false, true, false, false, true, false, false};
  auto row_prim_for = [&](int index) -> Primitive {
    if (index == 9) {
      return selection;
    }
    return (index % 2 == 0) ? panelAlt : panel;
  };

  for (int i = 0; i < 11; ++i) {
    Primitive rowPrim = row_prim_for(i);
    add_rect_node(frame, treePanel, 8.0f, rowY + i * rowStep, rowW, rowH, rowPrim);
    if (i == 9) {
      add_rect_node(frame, treePanel, 8.0f, rowY + i * rowStep, 3.0f, rowH, accentBlue);
    }
  }

  for (int i = 0; i < 11; ++i) {
    float rowY0 = rowY + i * rowStep;
    float caretSize = 10.0f;
    float glyphX = 14.0f + static_cast<float>(indentLevels[i]) * 12.0f;
    float glyphCenterY = rowY0 + rowH * 0.5f;
    if (indentLevels[i] > 0) {
      int parentIndex = -1;
      for (int j = i - 1; j >= 0; --j) {
        if (indentLevels[j] == indentLevels[i] - 1) {
          parentIndex = j;
          break;
        }
      }
      if (parentIndex >= 0) {
        float parentCenterY = rowY + parentIndex * rowStep + rowH * 0.5f;
        float trunkX = 14.0f + static_cast<float>(indentLevels[i] - 1) * 12.0f + caretSize * 0.5f;
        float linkEndX = glyphX + caretSize * 0.5f;
        if (hasChildren[i]) {
          linkEndX = glyphX - 4.0f;
        }
        float y0 = std::min(parentCenterY, glyphCenterY);
        float y1 = std::max(parentCenterY, glyphCenterY);
        float lineH = std::max(1.0f, y1 - y0);
        add_rect_node(frame, treePanel, trunkX, y0, 1.0f, lineH, scrollTrack);
        float linkW = linkEndX - trunkX;
        if (linkW > 0.5f) {
          add_rect_node(frame, treePanel, trunkX, glyphCenterY, linkW, 1.0f, scrollTrack);
        }
      }
    }
  }

  for (int i = 0; i < 11; ++i) {
    Primitive rowPrim = row_prim_for(i);
    float rowY0 = rowY + i * rowStep;
    float caretSize = 10.0f;
    float caretInset = 2.0f;
    float caretThickness = 2.0f;
    float glyphX = 14.0f + static_cast<float>(indentLevels[i]) * 12.0f;
    float glyphY = rowY0 + (rowH - caretSize) * 0.5f;
    if (indentLevels[i] > 0) {
      float maskPad = 2.0f;
      add_rect_node(frame,
                    treePanel,
                    glyphX - maskPad,
                    glyphY - maskPad,
                    caretSize + maskPad * 2.0f,
                    caretSize + maskPad * 2.0f,
                    rowPrim);
    }
    if (hasChildren[i]) {
      add_rect_node(frame, treePanel, glyphX, glyphY, caretSize, caretSize, panelStrong);
      add_rect_node(frame,
                    treePanel,
                    glyphX + caretInset,
                    glyphY + caretSize * 0.5f - caretThickness * 0.5f,
                    caretSize - caretInset * 2.0f,
                    caretThickness,
                    panelAlt);
      if (!expanded[i]) {
        add_rect_node(frame,
                      treePanel,
                      glyphX + caretSize * 0.5f - caretThickness * 0.5f,
                      glyphY + caretInset,
                      caretThickness,
                      caretSize - caretInset * 2.0f,
                      panelAlt);
      }
    } else {
      add_rect_node(frame,
                    treePanel,
                    glyphX + caretSize * 0.5f - 1.0f,
                    glyphY + caretSize * 0.5f - 1.0f,
                    2.0f,
                    2.0f,
                    panelAlt);
    }
  }

  float treeTrackX = (sidebarW - 24.0f) - 10.0f;
  add_rect_node(frame, treePanel, 8.0f, 30.0f, rowW, 1.0f, divider);
  add_rect_node(frame, treePanel, treeTrackX, 8.0f, 6.0f, contentH - 80.0f, scrollTrack);
  add_rect_node(frame, treePanel, treeTrackX, 60.0f, 6.0f, 90.0f, scrollThumb);

  add_rect_node(frame, contentNode, 16.0f, 14.0f, contentW - 32.0f, 32.0f, panelStrong);
  add_rect_node(frame, contentNode, 16.0f, 14.0f, 3.0f, 32.0f, accentBlue);
  add_rect_node(frame, contentNode, 16.0f, 60.0f, contentW - 32.0f, 110.0f, panel);
  float boardButtonW = 120.0f;
  float boardButtonH = 32.0f;
  float boardButtonX = contentW - 148.0f;
  float boardButtonY = 60.0f + 110.0f - boardButtonH - 12.0f;
  add_rect_node(frame, contentNode, boardButtonX, boardButtonY, boardButtonW, boardButtonH, accentBlue);
  float highlightHeaderY = 170.0f;
  float highlightHeaderH = 20.0f;
  add_rect_node(frame, contentNode, 16.0f, highlightHeaderY, contentW - 32.0f, highlightHeaderH, panelStrong);
  add_rect_node(frame, contentNode, 16.0f, highlightHeaderY, 3.0f, highlightHeaderH, accentBlue);
  add_rect_node(frame, contentNode, 16.0f, highlightHeaderY + highlightHeaderH + 2.0f, contentW - 32.0f, 1.0f, divider);

  float cardY = 196.0f;
  float cardW = 180.0f;
  float cardH = 120.0f;
  for (int i = 0; i < 3; ++i) {
    add_rect_node(frame, contentNode, 16.0f + i * (cardW + 16.0f), cardY, cardW, cardH, panelAlt);
  }

  float listY = 340.0f;
  float listHeaderY = listY - 20.0f;
  add_rect_node(frame, contentNode, 16.0f, listHeaderY - 6.0f, contentW - 64.0f, 1.0f, divider);
  add_rect_node(frame, contentNode, 16.0f, listHeaderY, contentW - 64.0f, 20.0f, panelStrong);
  add_rect_node(frame, contentNode, 16.0f, listHeaderY + 20.0f, contentW - 64.0f, 1.0f, divider);
  float listDividerX = contentW - 200.0f;
  add_rect_node(frame, contentNode, listDividerX, listHeaderY, 1.0f, 20.0f, divider);
  float statusCellX = listDividerX + 16.0f;
  float statusCellW = 120.0f;
  float listRowH = 28.0f;
  for (int i = 0; i < 6; ++i) {
    Primitive rowPrim = (i % 2 == 0) ? panelAlt : panel;
    add_rect_node(frame, contentNode, 16.0f, listY + i * listRowH, contentW - 64.0f, listRowH, rowPrim);
  }
  add_rect_node(frame, contentNode, listDividerX, listY, 1.0f, listRowH * 6.0f, divider);

  float contentTrackX = contentW - 12.0f;
  add_rect_node(frame, contentNode, contentTrackX, 12.0f, 6.0f, contentH - 24.0f, scrollTrack);
  add_rect_node(frame, contentNode, contentTrackX, 120.0f, 6.0f, 120.0f, scrollThumb);
  add_rect_node(frame, contentNode, 16.0f, contentH - 12.0f, contentW - 64.0f, 6.0f, scrollTrack);
  add_rect_node(frame, contentNode, 140.0f, contentH - 12.0f, 120.0f, 6.0f, scrollThumb);

  add_rect_node(frame, inspectorNode, 16.0f, 14.0f, inspectorW - 32.0f, 32.0f, panelStrong);
  add_rect_node(frame, inspectorNode, 16.0f, 14.0f, 3.0f, 32.0f, accentBlue);
  add_rect_node(frame, inspectorNode, 16.0f, 56.0f, inspectorW - 32.0f, 90.0f, panelAlt);
  add_rect_node(frame, inspectorNode, 24.0f, 68.0f, inspectorW - 64.0f, 22.0f, panelStrong);
  add_rect_node(frame, inspectorNode, 24.0f, 68.0f, 3.0f, 22.0f, accentBlue);
  add_rect_node(frame, inspectorNode, 16.0f, 164.0f, inspectorW - 32.0f, 140.0f, panelAlt);
  add_rect_node(frame, inspectorNode, 24.0f, 176.0f, inspectorW - 64.0f, 22.0f, panelStrong);
  add_rect_node(frame, inspectorNode, 24.0f, 176.0f, 3.0f, 22.0f, accentBlue);
  float opacityRowY = 254.0f;
  float opacityTextH = 16.0f;
  float opacityGap = 8.0f;
  float opacityTrackH = 6.0f;
  float opacityTrackY = opacityRowY + opacityTextH + opacityGap;
  float opacityRowH = opacityTextH + opacityTrackH + opacityGap;
  float opacityTrackW = inspectorW - 48.0f;
  float opacityFillW = opacityTrackW * 0.85f;
  add_rect_node(frame, inspectorNode, 24.0f, opacityTrackY, opacityTrackW, opacityTrackH, panel);
  add_rect_node(frame, inspectorNode, 24.0f, opacityTrackY, opacityFillW, opacityTrackH, accentBlue);

  add_rect_node(frame, inspectorNode, 16.0f, contentH - 56.0f, inspectorW - 32.0f, 32.0f, accentBlue);

  LayoutEngine engine;
  LayoutOutput layout;
  engine.layout(frame, layout);

  PrimeFrame::RenderBatch pfBatch;
  flattenToRenderBatch(frame, layout, pfBatch);

  PrimeManifest::RenderBatch batch;
  batch.assumeFrontToBack = false;
  add_clear(batch, PrimeManifest::PackRGBA8(PrimeManifest::Color{10, 14, 20, 255}));

  auto colors_close = [](Color const& a, Color const& b) -> bool {
    float eps = 0.02f;
    return std::abs(a.r - b.r) < eps && std::abs(a.g - b.g) < eps && std::abs(a.b - b.b) < eps &&
           std::abs(a.a - b.a) < eps;
  };

  auto theme_color_pf = [&](ColorToken token) -> Color {
    if (!defaultTheme || defaultTheme->palette.empty()) {
      return Color{0.0f, 0.0f, 0.0f, 1.0f};
    }
    return defaultTheme->palette[static_cast<size_t>(token)];
  };

  for (DrawCommand const& cmd : pfBatch.commands) {
    if (cmd.type == PrimeFrame::CommandType::Rect ||
        cmd.type == PrimeFrame::CommandType::ImagePlaceholder) {
      float rectW = static_cast<float>(cmd.x1 - cmd.x0);
      float rectH = static_cast<float>(cmd.y1 - cmd.y0);
      float radius = 0.0f;
      if (rectH <= 6.0f && colors_close(cmd.rectStyle.fill, theme_color_pf(ColorScrollThumb))) {
        radius = 4.0f;
      } else if (rectH <= 6.0f && colors_close(cmd.rectStyle.fill, theme_color_pf(ColorScrollTrack))) {
        radius = 3.0f;
      } else if (rectW <= 12.0f && rectH <= 12.0f &&
                 colors_close(cmd.rectStyle.fill, theme_color_pf(ColorPanelStrong))) {
        radius = 2.0f;
      } else if (rectH >= 30.0f && rectH <= 34.0f) {
        if (colors_close(cmd.rectStyle.fill, theme_color_pf(ColorAccent))) {
          radius = 6.0f;
        } else if (colors_close(cmd.rectStyle.fill, theme_color_pf(ColorPanel))) {
          if (rectW <= 140.0f || rectW >= 300.0f) {
            radius = 6.0f;
          }
        }
      } else if (rectH >= 110.0f && rectH <= 130.0f &&
                 colors_close(cmd.rectStyle.fill, theme_color_pf(ColorPanelAlt))) {
        radius = 4.0f;
      }
      add_rect(batch, cmd, radius);
    }
  }

  auto& registry = PrimeManifest::GetFontRegistry();
#if defined(PRIMEFRAME_HAS_BUNDLED_FONT) && PRIMEFRAME_HAS_BUNDLED_FONT
  registry.addBundleDir(PRIMEFRAME_BUNDLED_FONT_DIR);
#endif
  registry.loadBundledFonts();
  registry.loadOsFallbackFonts();

  PrimeManifest::Typography title;
  title.size = 18.0f;
  title.weight = 600;
#if defined(PRIMEFRAME_HAS_BUNDLED_FONT) && PRIMEFRAME_HAS_BUNDLED_FONT
  title.fallback = PrimeManifest::FontFallbackPolicy::BundleOnly;
#else
  title.fallback = PrimeManifest::FontFallbackPolicy::BundleThenOS;
#endif
  title.lineHeight = title.size * 1.2f;

  PrimeManifest::Typography body = title;
  body.size = 14.0f;
  body.weight = 500;
  body.lineHeight = body.size * 1.4f;

  PrimeManifest::Typography small = body;
  small.size = 12.0f;
  small.weight = 500;
  small.lineHeight = small.size * 1.3f;

  auto theme_color = [&](ColorToken token) -> PrimeManifest::Color {
    if (!defaultTheme || defaultTheme->palette.empty()) {
      return PrimeManifest::Color{255, 255, 255, 255};
    }
    Color const& c = defaultTheme->palette[static_cast<size_t>(token)];
    return PrimeManifest::Color{to_u8(c.r), to_u8(c.g), to_u8(c.b), to_u8(c.a)};
  };
  uint8_t textBright = palette_index(batch, PrimeManifest::PackRGBA8(theme_color(ColorTextBright)));
  uint8_t textMuted = palette_index(batch, PrimeManifest::PackRGBA8(theme_color(ColorTextMuted)));
  uint8_t textAccent = palette_index(batch, PrimeManifest::PackRGBA8(PrimeManifest::Color{80, 158, 255, 255}));

  auto centered_text_y = [&](float rectY, float rectH, PrimeManifest::Typography const& type) -> int32_t {
    float lineH = type.lineHeight > 0.0f ? type.lineHeight : type.size;
    float y = rectY + (rectH - lineH) * 0.5f;
    return static_cast<int32_t>(std::lround(y));
  };
  auto measure_text_width = [&](std::string_view text, PrimeManifest::Typography const& type) -> int32_t {
    auto size = PrimeManifest::MeasureText(text, type);
    return static_cast<int32_t>(size.first);
  };

  auto add_text = [&](PrimeManifest::Typography const& type,
                      std::string_view text,
                      int32_t x,
                      int32_t y,
                      uint8_t color,
                      ClipRect clip) {
    uint8_t flags = clip.enabled ? PrimeManifest::TextFlagClip : 0u;
    auto result = PrimeManifest::AppendText(batch, text, type, 1.0f, x, y, color, 255, flags);
    if (result) {
      apply_text_clip(batch, result->textIndex, clip);
    } else {
      float fallbackSize = std::max(10.0f, type.size * 0.9f);
      add_bitmap_text(batch, text, x, y, fallbackSize, color, clip);
    }
  };

  ClipRect topbarClip = make_clip(0.0f, 0.0f, kWidth, topbarH);
  ClipRect sidebarClip = make_clip(0.0f, topbarH, sidebarW, contentH);
  ClipRect contentClip = make_clip(contentX, contentY, contentW, contentH);
  ClipRect inspectorClip = make_clip(kWidth - inspectorW, topbarH, inspectorW, contentH);
  ClipRect statusClip = make_clip(0.0f, kHeight - statusH, kWidth, statusH);

  ClipRect logoClip = topbarClip;
  ClipRect searchClip = make_clip(248.0f, 12.0f, 360.0f, 32.0f);
  ClipRect runClip = make_clip(kWidth - 220.0f, 12.0f, 88.0f, 32.0f);
  ClipRect shareClip = make_clip(kWidth - 120.0f, 12.0f, 88.0f, 32.0f);

  ClipRect sceneClip = make_clip(12.0f, topbarH + 12.0f, sidebarW - 24.0f, 20.0f);
  ClipRect hierarchyClip = make_clip(12.0f + 8.0f, topbarH + 44.0f + 8.0f, sidebarW - 24.0f - 20.0f, 20.0f);
  ClipRect treeClip = make_clip(12.0f, topbarH + 44.0f, sidebarW - 24.0f, contentH - 64.0f);

  std::string_view titleLabel = "PrimeFrame Studio";
  int32_t titleW = measure_text_width(titleLabel, title);
  int32_t titleX = static_cast<int32_t>((232.0f - static_cast<float>(titleW)) * 0.5f);
  add_text(title, titleLabel, titleX, centered_text_y(14.0f, 28.0f, title), textBright, logoClip);
  add_text(body, "Search...", 264, centered_text_y(12.0f, 32.0f, body), textMuted, searchClip);
  std::string_view runLabel = "Run";
  std::string_view shareLabel = "Share";
  int32_t runW = measure_text_width(runLabel, body);
  int32_t shareW = measure_text_width(shareLabel, body);
  add_text(body,
           runLabel,
           static_cast<int32_t>(kWidth - 220.0f) + (88 - runW) / 2,
           centered_text_y(12.0f, 32.0f, body),
           textBright,
           runClip);
  add_text(body,
           shareLabel,
           static_cast<int32_t>(kWidth - 120.0f) + (88 - shareW) / 2,
           centered_text_y(12.0f, 32.0f, body),
           textBright,
           shareClip);

  add_text(body, "Scene", 40, centered_text_y(topbarH + 12.0f, 20.0f, body), textBright, sceneClip);
  add_text(small,
           "Hierarchy",
           static_cast<int32_t>(40.0f),
           centered_text_y(topbarH + 44.0f + 8.0f, 20.0f, small),
           textMuted,
           hierarchyClip);

  float treePanelX = 12.0f;
  float treePanelY = topbarH + 44.0f;
  const char* treeItems[] = {
      "Root", "World", "Camera", "Lights", "Environment", "UI", "Sidebar", "Toolbar", "Panels", "TreeView", "Rows"};

  for (int i = 0; i < 11; ++i) {
    float indent = 28.0f + static_cast<float>(indentLevels[i]) * 12.0f;
    int32_t tx = static_cast<int32_t>(treePanelX + indent);
    float rowY0 = treePanelY + rowY + i * rowStep;
    int32_t ty = centered_text_y(rowY0, rowH, small);
    add_text(small, treeItems[i], tx, ty, (i == 9) ? textBright : textMuted, treeClip);
  }

  ClipRect contentHeaderClip = make_clip(contentX + 16.0f, contentY + 14.0f, contentW - 32.0f, 32.0f);
  ClipRect activeBoardClip = make_clip(contentX + 24.0f, contentY + 72.0f, 200.0f, 30.0f);
  float boardTextRight = boardButtonX - 16.0f;
  float boardTextClipW = boardTextRight - 24.0f;
  ClipRect activeBoardBodyClip = make_clip(contentX + 24.0f, contentY + 96.0f, boardTextClipW, 56.0f);
  ClipRect primaryActionClip = make_clip(contentX + boardButtonX, contentY + boardButtonY, boardButtonW, boardButtonH);
  ClipRect highlightClip = make_clip(contentX + 16.0f, contentY + highlightHeaderY, contentW - 32.0f, highlightHeaderH);

  add_text(title,
           "Overview",
           static_cast<int32_t>(contentX + 32.0f),
           centered_text_y(contentY + 14.0f, 32.0f, title),
           textBright,
           contentHeaderClip);
  add_text(small,
           "Active Board",
           static_cast<int32_t>(contentX + 32.0f),
           centered_text_y(contentY + 72.0f, 30.0f, small),
           textMuted,
           activeBoardClip);
  add_text(small,
           "Lorem ipsum dolor sit amet, consectetur adipiscing elit.",
           static_cast<int32_t>(contentX + 32.0f),
           centered_text_y(contentY + 96.0f, 16.0f, small),
           textMuted,
           activeBoardBodyClip);
  add_text(small,
           "Sed do eiusmod tempor incididunt ut labore et dolore.",
           static_cast<int32_t>(contentX + 32.0f),
           centered_text_y(contentY + 114.0f, 16.0f, small),
           textMuted,
           activeBoardBodyClip);
  add_text(small,
           "Ut enim ad minim veniam, quis nostrud exercitation.",
           static_cast<int32_t>(contentX + 32.0f),
           centered_text_y(contentY + 132.0f, 16.0f, small),
           textMuted,
           activeBoardBodyClip);
  std::string_view primaryLabel = "Primary Action";
  int32_t primaryW = measure_text_width(primaryLabel, body);
  add_text(body,
           primaryLabel,
           static_cast<int32_t>(contentX + boardButtonX) + (static_cast<int32_t>(boardButtonW) - primaryW) / 2,
           centered_text_y(contentY + boardButtonY, boardButtonH, body),
           textBright,
           primaryActionClip);
  add_text(small,
           "Highlights",
           static_cast<int32_t>(contentX + 32.0f),
           centered_text_y(contentY + highlightHeaderY, highlightHeaderH, small),
           textBright,
           highlightClip);

  for (int i = 0; i < 3; ++i) {
    int32_t tx = static_cast<int32_t>(contentX + 32.0f + i * 196.0f);
    int32_t ty = centered_text_y(contentY + cardY + 16.0f, 18.0f, small);
    ClipRect cardClip = make_clip(contentX + 16.0f + i * (cardW + 16.0f), contentY + cardY, cardW, cardH);
    add_text(small, "Card", tx, ty, textBright, cardClip);
    add_text(small, "Detail", tx, centered_text_y(contentY + cardY + 44.0f, 14.0f, small), textMuted, cardClip);
  }

  ClipRect listHeaderClip = make_clip(contentX + 16.0f, contentY + listHeaderY, contentW - 64.0f, 20.0f);
  std::string_view listLabel = "Item";
  std::string_view statusLabel = "Status";
  add_text(small,
           listLabel,
           static_cast<int32_t>(contentX + 32.0f),
           centered_text_y(contentY + listHeaderY, 20.0f, small),
           textBright,
           listHeaderClip);
  add_text(small,
           statusLabel,
           static_cast<int32_t>(contentX + statusCellX),
           centered_text_y(contentY + listHeaderY, 20.0f, small),
           textBright,
           make_clip(contentX + statusCellX, contentY + listHeaderY, statusCellW, 20.0f));

  for (int i = 0; i < 6; ++i) {
    float rowY0 = contentY + listY + i * listRowH;
    int32_t ty = centered_text_y(rowY0, listRowH, small);
    ClipRect rowClip = make_clip(contentX + 16.0f, contentY + listY + i * listRowH, contentW - 64.0f, listRowH);
    add_text(small, "Item Row", static_cast<int32_t>(contentX + 32.0f), ty, textBright, rowClip);
    add_text(small,
             "Ready",
             static_cast<int32_t>(contentX + statusCellX),
             ty,
             textMuted,
             rowClip);
  }

  ClipRect inspectorHeaderClip = make_clip(kWidth - inspectorW + 16.0f, topbarH + 14.0f, inspectorW - 32.0f, 32.0f);
  ClipRect inspectorPropsClip = make_clip(kWidth - inspectorW + 16.0f, topbarH + 56.0f, inspectorW - 32.0f, 90.0f);
  ClipRect inspectorTransformClip = make_clip(kWidth - inspectorW + 16.0f, topbarH + 164.0f, inspectorW - 32.0f, 140.0f);
  ClipRect publishClip = make_clip(kWidth - inspectorW + 16.0f, topbarH + contentH - 56.0f, inspectorW - 32.0f, 32.0f);

  add_text(body,
           "Inspector",
           static_cast<int32_t>(kWidth - inspectorW + 32.0f),
           centered_text_y(topbarH + 14.0f, 32.0f, body),
           textBright,
           inspectorHeaderClip);
  add_text(small,
           "Properties",
           static_cast<int32_t>(kWidth - inspectorW + 32.0f),
           centered_text_y(topbarH + 68.0f, 22.0f, small),
           textBright,
           inspectorPropsClip);
  std::string_view nameLabel = "Name";
  std::string_view tagLabel = "Tag";
  std::string_view nameValue = "SceneRoot";
  std::string_view tagValue = "Environment";
  int32_t nameValueW = measure_text_width(nameValue, small);
  int32_t tagValueW = measure_text_width(tagValue, small);
  float propsRowH = 12.0f;
  float propsNameY = topbarH + 102.0f;
  float propsTagY = topbarH + 126.0f;
  add_text(small,
           nameLabel,
           static_cast<int32_t>(kWidth - inspectorW + 32.0f),
           centered_text_y(propsNameY, propsRowH, small),
           textMuted,
           inspectorPropsClip);
  add_text(small,
           nameValue,
           static_cast<int32_t>(kWidth - 32.0f) - nameValueW,
           centered_text_y(propsNameY, propsRowH, small),
           textBright,
           inspectorPropsClip);
  add_text(small,
           tagLabel,
           static_cast<int32_t>(kWidth - inspectorW + 32.0f),
           centered_text_y(propsTagY, propsRowH, small),
           textMuted,
           inspectorPropsClip);
  add_text(small,
           tagValue,
           static_cast<int32_t>(kWidth - 32.0f) - tagValueW,
           centered_text_y(propsTagY, propsRowH, small),
           textBright,
           inspectorPropsClip);
  add_text(small,
           "Transform",
           static_cast<int32_t>(kWidth - inspectorW + 32.0f),
           centered_text_y(topbarH + 176.0f, 22.0f, small),
           textBright,
           inspectorTransformClip);
  std::string_view positionLabel = "Position";
  std::string_view scaleLabel = "Scale";
  std::string_view positionValue = "0, 0, 0";
  std::string_view scaleValue = "1, 1, 1";
  int32_t positionValueW = measure_text_width(positionValue, small);
  int32_t scaleValueW = measure_text_width(scaleValue, small);
  add_text(small,
           positionLabel,
           static_cast<int32_t>(kWidth - inspectorW + 32.0f),
           centered_text_y(topbarH + 210.0f, 12.0f, small),
           textMuted,
           inspectorTransformClip);
  add_text(small,
           positionValue,
           static_cast<int32_t>(kWidth - 32.0f) - positionValueW,
           centered_text_y(topbarH + 210.0f, 12.0f, small),
           textBright,
           inspectorTransformClip);
  add_text(small,
           scaleLabel,
           static_cast<int32_t>(kWidth - inspectorW + 32.0f),
           centered_text_y(topbarH + 234.0f, 12.0f, small),
           textMuted,
           inspectorTransformClip);
  add_text(small,
           scaleValue,
           static_cast<int32_t>(kWidth - 32.0f) - scaleValueW,
           centered_text_y(topbarH + 234.0f, 12.0f, small),
           textBright,
           inspectorTransformClip);
  std::string_view opacityLabel = "Opacity";
  std::string_view opacityValue = "85%";
  int32_t opacityValueW = measure_text_width(opacityValue, small);
  float opacityTextY = topbarH + opacityRowY;
  add_text(small,
           opacityLabel,
           static_cast<int32_t>(kWidth - inspectorW + 32.0f),
           centered_text_y(opacityTextY, opacityTextH, small),
           textMuted,
           inspectorTransformClip);
  add_text(small,
           opacityValue,
           static_cast<int32_t>(kWidth - 32.0f) - opacityValueW,
           centered_text_y(opacityTextY, opacityTextH, small),
           textBright,
           inspectorTransformClip);
  std::string_view publishLabel = "Publish";
  int32_t publishW = measure_text_width(publishLabel, body);
  add_text(body,
           publishLabel,
           static_cast<int32_t>(kWidth - inspectorW + 16.0f) + (static_cast<int32_t>(inspectorW - 32.0f) - publishW) / 2,
           centered_text_y(topbarH + contentH - 56.0f, 32.0f, body),
           textBright,
           publishClip);

  std::string_view statusLeft = "Ready";
  std::string_view statusRight = "PrimeFrame Demo";
  add_text(small,
           statusLeft,
           16,
           centered_text_y(kHeight - statusH, statusH, small),
           textMuted,
           statusClip);
  int32_t statusRightW = measure_text_width(statusRight, small);
  add_text(small,
           statusRight,
           static_cast<int32_t>(kWidth - 16.0f) - statusRightW,
           centered_text_y(kHeight - statusH, statusH, small),
           textMuted,
           statusClip);

  uint32_t widthPx = static_cast<uint32_t>(kWidth);
  uint32_t heightPx = static_cast<uint32_t>(kHeight);
  std::vector<uint8_t> buffer(widthPx * heightPx * 4, 0);
  PrimeManifest::RenderTarget target{std::span<uint8_t>(buffer), widthPx, heightPx, widthPx * 4};

  PrimeManifest::OptimizedBatch optimized;
  PrimeManifest::OptimizeRenderBatch(target, batch, optimized);
  PrimeManifest::RenderOptimized(target, batch, optimized);

  return write_ppm(outPath, target) ? 0 : 1;
}
