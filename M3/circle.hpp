#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "shape.hpp"

namespace abramov
{
  struct Circle final: Shape
  {
    Circle(double r, double x, double y);
    std::ostream &show(std::ostream &out = std::cout) const noexcept override;
    rectangle_t frame() const noexcept override;
    void rotate(double rad) noexcept override;
    bool isPointIn(double x, double y) const noexcept override;
    char flag() const noexcept override;
    std::vector< double > serialize() const override;
  private:
    double r;
    double x;
    double y;
  };
}

#endif
