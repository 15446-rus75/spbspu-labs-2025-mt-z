#include "circle.hpp"

abramov::Circle::Circle(double r, double x, double y):
  r(r),
  x(x),
  y(y)
{}

std::ostream &abramov::Circle::show(std::ostream &out) const noexcept
{
  out << r << ' ' << '(' << ' ' << x << ' ' << y << ' ' << ')';
  return out;
}

abramov::rectangle_t abramov::Circle::frame() const noexcept
{
  return rectangle_t{ x - r, y - r, x + r, y + r };
}

void abramov::Circle::rotate([[maybe_unused]] double rad) noexcept
{
}
