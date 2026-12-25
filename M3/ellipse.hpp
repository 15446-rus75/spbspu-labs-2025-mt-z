#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include "shape.hpp"

namespace abramov
{
  struct Ellipse final: Shape
  {
    Ellipse(double r_x, double r_y, double x, double y, double angle = 0);
    std::ostream &show(std::ostream &out = std::cout) const noexcept override;
    rectangle_t frame() const noexcept override;
    void rotate(double rad) noexcept override;
    bool isPointIn(double x, double y) const noexcept override;
    char flag() const noexcept override;
    std::vector< double > serialize() const override;
  private:
    double r_x;
    double r_y;
    double x;
    double y;
    double angle;
  };
}

#endif
