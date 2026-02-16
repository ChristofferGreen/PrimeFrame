#include "PrimeFrame/Flatten.h"
#include "PrimeFrame/Frame.h"
#include "PrimeFrame/Layout.h"

#include "PrimeManifest/renderer/Optimizer2D.hpp"
#include "PrimeManifest/renderer/Renderer2D.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <span>
#include <string>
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

void add_rect(PrimeManifest::RenderBatch& batch, DrawCommand const& cmd) {
  uint32_t idx = static_cast<uint32_t>(batch.rects.x0.size());
  batch.rects.x0.push_back(cmd.x0);
  batch.rects.y0.push_back(cmd.y0);
  batch.rects.x1.push_back(cmd.x1);
  batch.rects.y1.push_back(cmd.y1);

  uint32_t color = pack_color(cmd.rectStyle.fill, cmd.rectStyle.opacity);
  uint8_t colorIndex = palette_index(batch, color);
  batch.rects.colorIndex.push_back(colorIndex);
  batch.rects.radiusQ8_8.push_back(0);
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

Primitive make_rect(float r, float g, float b, float a = 1.0f) {
  Primitive prim;
  prim.type = PrimitiveType::Rect;
  prim.rect.overrideStyle.fill = PrimeFrame::Color{r, g, b, 1.0f};
  prim.rect.overrideStyle.opacity = a;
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

  Frame frame;
  NodeId root = frame.createNode();
  frame.addRoot(root);
  Node* rootNode = frame.getNode(root);
  rootNode->layout = LayoutType::None;
  rootNode->sizeHint.width.preferred = 800.0f;
  rootNode->sizeHint.height.preferred = 500.0f;

  Primitive background = make_rect(0.08f, 0.10f, 0.14f);
  rootNode->primitives.push_back(frame.addPrimitive(background));

  Primitive topbar = make_rect(0.14f, 0.17f, 0.24f);
  Primitive sidebar = make_rect(0.12f, 0.14f, 0.20f);
  Primitive content = make_rect(0.16f, 0.18f, 0.26f);
  Primitive card = make_rect(0.22f, 0.26f, 0.36f);
  Primitive button = make_rect(0.82f, 0.46f, 0.26f);
  Primitive badge = make_rect(0.95f, 0.74f, 0.20f);

  add_rect_node(frame, root, 0.0f, 0.0f, 800.0f, 60.0f, topbar);
  add_rect_node(frame, root, 0.0f, 60.0f, 180.0f, 440.0f, sidebar);

  NodeId contentNode = add_rect_node(frame, root, 180.0f, 60.0f, 620.0f, 440.0f, content);
  add_rect_node(frame, contentNode, 40.0f, 40.0f, 280.0f, 160.0f, card);
  add_rect_node(frame, contentNode, 40.0f, 230.0f, 120.0f, 36.0f, button);
  add_rect_node(frame, contentNode, 360.0f, 30.0f, 60.0f, 24.0f, badge);

  LayoutEngine engine;
  LayoutOutput layout;
  engine.layout(frame, layout);

  PrimeFrame::RenderBatch pfBatch;
  flattenToRenderBatch(frame, layout, pfBatch);

  PrimeManifest::RenderBatch batch;
  batch.assumeFrontToBack = false;
  add_clear(batch, PrimeManifest::PackRGBA8(PrimeManifest::Color{10, 14, 20, 255}));

  for (DrawCommand const& cmd : pfBatch.commands) {
    if (cmd.type == PrimeFrame::CommandType::Rect ||
        cmd.type == PrimeFrame::CommandType::ImagePlaceholder) {
      add_rect(batch, cmd);
    }
  }

  uint32_t width = 800;
  uint32_t height = 500;
  std::vector<uint8_t> buffer(width * height * 4, 0);
  PrimeManifest::RenderTarget target{std::span<uint8_t>(buffer), width, height, width * 4};

  PrimeManifest::OptimizedBatch optimized;
  PrimeManifest::OptimizeRenderBatch(target, batch, optimized);
  PrimeManifest::RenderOptimized(target, batch, optimized);

  return write_ppm(outPath, target) ? 0 : 1;
}
