#ifndef SHAPE_HPP
#define SHAPE_HPP

#include <vector>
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

  std::ostream &operator<<(std::ostream &out, const rectangle_t &rect);

  struct Shape
  {
    virtual ~Shape() = default;
    virtual std::ostream &show(std::ostream &out = std::cout) const noexcept = 0;
    virtual rectangle_t frame() const noexcept = 0;
    virtual void rotate(double rad) noexcept = 0;
    virtual bool isPointIn(double x, double y) const noexcept = 0;
    virtual char flag() const noexcept = 0;
    virtual std::vector< double > serialize() const = 0;
  };
}

#endif
