#pragma once

#include <cstdint>

#include "PrimeFrame/Events.h"
#include "PrimeFrame/Benchmark.h"
#include "PrimeFrame/Flatten.h"
#include "PrimeFrame/Focus.h"
#include "PrimeFrame/Frame.h"
#include "PrimeFrame/Layout.h"
#include "PrimeFrame/PrimeManifestAdapter.h"
#include "PrimeFrame/TextLayoutService.h"
#include "PrimeFrame/TextShaping.h"
#include "PrimeFrame/Theme.h"
#include "PrimeFrame/Types.h"

namespace PrimeFrame {

struct Version {
  static constexpr uint32_t Major = 0;
  static constexpr uint32_t Minor = 1;
  static constexpr uint32_t Patch = 0;
};

} // namespace PrimeFrame
