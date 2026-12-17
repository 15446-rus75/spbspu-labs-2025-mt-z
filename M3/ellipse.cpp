#include "ellipse.hpp"
#include <cmath>

abramov::Ellipse::Ellipse(double r_x, double r_y, double x, double y):
  r_x(r_x),
  r_y(r_y),
  x(x),
  y(y),
  angle(0.0)
{}

std::ostream &abramov::Ellipse::show(std::ostream &out) const noexcept
{
  out << r_x << ' ' << r_y << ' ' << '(' << x << ' ' << y << ')';
  return out;
}

abramov::rectangle_t abramov::Ellipse::frame() const noexcept
{
  double x1 = x - r_x;
  double y1 = y - r_y;
  double x2 = x + r_x;
  double y2 = y + r_y;
  x1 = (x1 - x) * std::cos(angle) - (y1 - y) * std::sin(angle) + x1;
  y1 = (x1 - x) * std::sin(angle) + (y1 - y) * std::cos(angle) + y1;
  x2 = (x2 - x) * std::cos(angle) - (y2 - y) * std::sin(angle) + x2;
  y1 = (x2 - x) * std::sin(angle) + (y2 - y) * std::cos(angle) + y2;
  if (x1 < x2)
  {
    return rectangle_t{ x1, y1, x2, y2 };
  }
  else
  {
    return rectangle_t{ x2, y2, x1, y1 };
  }
}

void abramov::Ellipse::rotate(double rad) noexcept
{
  angle += rad;
}
