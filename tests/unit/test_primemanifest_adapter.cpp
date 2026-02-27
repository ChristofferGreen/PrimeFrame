#include "PrimeFrame/PrimeManifestAdapter.h"

#include "PrimeManifest/renderer/Renderer2D.hpp"
#include "PrimeManifest/text/TextLayout.hpp"
#include "PrimeManifest/text/Typography.hpp"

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
  CHECK(stats.textCommandsConverted == 0);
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
  PrimeManifestAdapterOptions options;
  options.textLayoutResolver = [](DrawCommand const&, PrimeManifest::Typography const&, float) {
    return std::shared_ptr<PrimeManifest::TextRun>{};
  };
  PrimeManifestAdapterStats stats = appendPrimeFrameRenderBatchToPrimeManifest(source, destination, options);

  CHECK(stats.rectCommandsConverted == 0);
  CHECK(stats.imageCommandsConverted == 0);
  CHECK(stats.textCommandsConverted == 0);
  CHECK(stats.textCommandsSkipped == 1);
  CHECK(stats.textCacheMisses == 1);
  CHECK(stats.textCacheHits == 0);
  CHECK(destination.commands.empty());
}

TEST_CASE("adapter converts text through cache-keyed resolver") {
  RenderBatch source;

  DrawCommand text;
  text.type = CommandType::Text;
  text.text = "Hello";
  text.textStyle.font = 2;
  text.textStyle.size = 15.0f;
  text.textStyle.weight = 500.0f;
  text.textStyle.tracking = 0.15f;
  text.textStyle.color = Color{0.2f, 0.8f, 0.1f, 1.0f};
  text.textWrap = WrapMode::Word;
  text.textMaxWidth = 64.0f;
  text.clipEnabled = true;
  text.clip = RoundedRect{1, 2, 20, 21};
  source.commands.push_back(text);
  source.commands.push_back(text);

  uint32_t resolveCalls = 0;
  PrimeManifestAdapterOptions options;
  options.textLayoutResolver = [&](DrawCommand const&, PrimeManifest::Typography const&, float) {
    resolveCalls++;
    auto run = std::make_shared<PrimeManifest::TextRun>();
    run->width = 24.0f;
    run->height = 8.0f;
    run->baseline = 6.0f;
    return run;
  };

  PrimeManifest::RenderBatch destination;
  PrimeManifestAdapterStats stats = appendPrimeFrameRenderBatchToPrimeManifest(source, destination, options);

  CHECK(resolveCalls == 1);
  CHECK(stats.textCommandsConverted == 2);
  CHECK(stats.textCommandsSkipped == 0);
  CHECK(stats.textCacheMisses == 1);
  CHECK(stats.textCacheHits == 1);
  REQUIRE(destination.commands.size() == 2);
  CHECK(destination.commands[0].type == PrimeManifest::CommandType::Text);
  CHECK(destination.commands[1].type == PrimeManifest::CommandType::Text);
  REQUIRE(destination.text.flags.size() == 2);
  CHECK((destination.text.flags[0] & PrimeManifest::TextFlagClip) != 0u);
  CHECK(destination.text.clipX0[0] == 1);
  CHECK(destination.text.clipY0[0] == 2);
  CHECK(destination.text.clipX1[0] == 20);
  CHECK(destination.text.clipY1[0] == 21);
}

TEST_CASE("adapter applies explicit font-id mapping policy") {
  RenderBatch source;

  DrawCommand text;
  text.type = CommandType::Text;
  text.text = "mapped";
  text.textStyle.font = 7;
  source.commands.push_back(text);

  std::string seenFamily;
  PrimeManifestAdapterOptions options;
  options.fontFamilyMapping.defaultFamily = "fallback-family";
  options.fontFamilyMapping.familyByFontId.emplace(7u, "headline-family");
  options.textLayoutResolver = [&](DrawCommand const&, PrimeManifest::Typography const& typography, float) {
    seenFamily = typography.family;
    auto run = std::make_shared<PrimeManifest::TextRun>();
    run->width = 8.0f;
    run->height = 8.0f;
    return run;
  };

  PrimeManifest::RenderBatch destination;
  PrimeManifestAdapterStats stats = appendPrimeFrameRenderBatchToPrimeManifest(source, destination, options);

  CHECK(stats.textCommandsConverted == 1);
  CHECK(stats.textCommandsSkipped == 0);
  CHECK(seenFamily == "headline-family");
}

TEST_CASE("adapter uses policy default family for unmapped font id") {
  RenderBatch source;

  DrawCommand text;
  text.type = CommandType::Text;
  text.text = "fallback";
  text.textStyle.font = 99;
  source.commands.push_back(text);

  std::string seenFamily;
  PrimeManifestAdapterOptions options;
  options.fontFamilyMapping.defaultFamily = "ui-sans";
  options.textLayoutResolver = [&](DrawCommand const&, PrimeManifest::Typography const& typography, float) {
    seenFamily = typography.family;
    auto run = std::make_shared<PrimeManifest::TextRun>();
    run->width = 8.0f;
    run->height = 8.0f;
    return run;
  };

  PrimeManifest::RenderBatch destination;
  PrimeManifestAdapterStats stats = appendPrimeFrameRenderBatchToPrimeManifest(source, destination, options);

  CHECK(stats.textCommandsConverted == 1);
  CHECK(stats.textCommandsSkipped == 0);
  CHECK(seenFamily == "ui-sans");
}

TEST_CASE("font family resolver overrides mapping policy") {
  RenderBatch source;

  DrawCommand text;
  text.type = CommandType::Text;
  text.text = "override";
  text.textStyle.font = 11;
  source.commands.push_back(text);

  std::string seenFamily;
  PrimeManifestAdapterOptions options;
  options.fontFamilyMapping.defaultFamily = "ui-default";
  options.fontFamilyMapping.familyByFontId.emplace(11u, "mapped-family");
  options.fontFamilyResolver = [](FontId) { return std::string{"resolver-family"}; };
  options.textLayoutResolver = [&](DrawCommand const&, PrimeManifest::Typography const& typography, float) {
    seenFamily = typography.family;
    auto run = std::make_shared<PrimeManifest::TextRun>();
    run->width = 8.0f;
    run->height = 8.0f;
    return run;
  };

  PrimeManifest::RenderBatch destination;
  PrimeManifestAdapterStats stats = appendPrimeFrameRenderBatchToPrimeManifest(source, destination, options);

  CHECK(stats.textCommandsConverted == 1);
  CHECK(stats.textCommandsSkipped == 0);
  CHECK(seenFamily == "resolver-family");
}

TEST_SUITE_END();
