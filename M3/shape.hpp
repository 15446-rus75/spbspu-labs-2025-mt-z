#ifndef SHAPE_HPP
#define SHAPE_HPP

#include <iostream>

namespace abramov
{
  struct rectangle_t
  {
    double x1;
    double y1;
    double x2;
    double y2;
  };

  struct Shape
  {
    virtual ~Shape() = default;
    virtual std::ostream &show(std::ostream &out = std::cout) const noexcept = 0;
    virtual rectangle_t frame() const noexcept = 0;
    virtual void rotate(double rad) noexcept = 0;
  };
}

#endif
