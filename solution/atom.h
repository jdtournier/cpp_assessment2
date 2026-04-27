#pragma once

#include <string>

#include "vec3.h"

// A lightweight object to hold the relevant information about each atom:
struct Atom {
  std::string  symbol;
  Vec3<double> pos;
};
