#include <cstdint>

namespace PrimeFrame {

namespace {

int anonymous_helper(int value) {
  return value + 1;
}

} // namespace

class GoodWidget {
public:
  GoodWidget() = default;
  ~GoodWidget() = default;

  int memberFunction(int value) const {
    return anonymous_helper(value + MaxCount);
  }

  static constexpr int MaxCount = 2;
};

static int file_local_helper(int value) {
  return value + GoodWidget::MaxCount;
}

int lowerCamelFreeFunction() {
  GoodWidget widget;
  return widget.memberFunction(file_local_helper(3));
}

} // namespace PrimeFrame
