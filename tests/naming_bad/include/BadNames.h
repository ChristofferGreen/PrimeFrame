#pragma once

struct bad_struct {
  int valueField = 0;
};

using bad_alias = int;

constexpr int kBadConstant = 1;

int BadFunctionName();
