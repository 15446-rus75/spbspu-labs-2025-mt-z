#ifndef AREA_HPP
#define AREA_HPP

#include "shape_set.hpp"

namespace abramov
{
  double getSetArea(const ShapeSet &set, size_t threads, size_t tries, long long int seed = 1);
}

#endif
