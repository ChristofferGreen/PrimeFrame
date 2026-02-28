#pragma once

struct bad_struct {
  int valueField = 0;
};

using bad_alias = int;
typedef int bad_typedef;

constexpr int
    kBadConstant = 1;

class bad_class final {
public:
  int
  BadMethod(int value) const;
};

int
BadFunctionName();
