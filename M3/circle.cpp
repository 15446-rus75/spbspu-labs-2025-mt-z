#include "circle.hpp"
#include <cmath>

abramov::Circle::Circle(double r, double x, double y):
  r(r),
  x(x),
  y(y)
{
  if (r <= 0)
  {
    throw std::logic_error("Radius must be positive");
  }
}

std::ostream &abramov::Circle::show(std::ostream &out) const noexcept
{
  out << r << ' ' << '(' << x << ' ' << y << ')';
  return out;
}

abramov::rectangle_t abramov::Circle::frame() const noexcept
{
  return rectangle_t{ x - r, y - r, x + r, y + r };
}

void abramov::Circle::rotate([[maybe_unused]] double rad) noexcept
{
}

bool abramov::Circle::isPointIn(double x, double y) const noexcept
{
  return std::sqrt((this->x - x) * (this->x - x) + (this->y - y) * (this->y - y)) <= r;
}

char abramov::Circle::flag() const noexcept
{
  return 0;
}

std::vector< double > abramov::Circle::serialize() const
{
  return std::vector< double >{ r, x, y };
}
