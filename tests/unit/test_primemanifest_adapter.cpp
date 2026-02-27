#include "PrimeFrame/PrimeManifestAdapter.h"

#include "PrimeManifest/renderer/Renderer2D.hpp"

#include "third_party/doctest.h"

using namespace PrimeFrame;

TEST_SUITE_BEGIN("primeframe.primemanifest_adapter");

namespace {
float fixed_radius(DrawCommand const&) {
  return 2.5f;
}
} // namespace

TEST_CASE("adapter converts rect and image commands") {
  RenderBatch source;

  DrawCommand rect;
  rect.type = CommandType::Rect;
  rect.x0 = 10;
  rect.y0 = 20;
  rect.x1 = 30;
  rect.y1 = 40;
  rect.clipEnabled = true;
  rect.clip = RoundedRect{1, 2, 3, 4};
  rect.rectStyle.fill = Color{1.0f, 0.0f, 0.0f, 1.0f};
  source.commands.push_back(rect);

  DrawCommand image = rect;
  image.type = CommandType::ImagePlaceholder;
  source.commands.push_back(image);

  PrimeManifest::RenderBatch destination;
  destination.assumeFrontToBack = false;

  PrimeManifestAdapterOptions options;
  options.addClearCommand = true;
  options.clearColorRgba8 = PrimeManifest::PackRGBA8(PrimeManifest::Color{1, 2, 3, 255});
  options.rectRadiusResolver = fixed_radius;

  PrimeManifestAdapterStats stats = appendPrimeFrameRenderBatchToPrimeManifest(source, destination, options);

  CHECK(stats.rectCommandsConverted == 1);
  CHECK(stats.imageCommandsConverted == 1);
  CHECK(stats.textCommandsSkipped == 0);
  CHECK(destination.commands.size() == 3);
  CHECK(destination.commands[0].type == PrimeManifest::CommandType::Clear);
  CHECK(destination.commands[1].type == PrimeManifest::CommandType::Rect);
  CHECK(destination.commands[2].type == PrimeManifest::CommandType::Rect);
  CHECK(destination.rects.radiusQ8_8.size() == 2);
  CHECK(destination.rects.radiusQ8_8[0] == static_cast<uint16_t>(2.5f * 256.0f));
  CHECK((destination.rects.flags[0] & PrimeManifest::RectFlagClip) != 0u);
  CHECK(destination.palette.enabled);
}

TEST_CASE("adapter tracks skipped text commands") {
  RenderBatch source;

  DrawCommand text;
  text.type = CommandType::Text;
  text.text = "Hello";
  source.commands.push_back(text);

  PrimeManifest::RenderBatch destination;
  PrimeManifestAdapterStats stats = appendPrimeFrameRenderBatchToPrimeManifest(source, destination);

  CHECK(stats.rectCommandsConverted == 0);
  CHECK(stats.imageCommandsConverted == 0);
  CHECK(stats.textCommandsSkipped == 1);
  CHECK(destination.commands.empty());
}

TEST_SUITE_END();
