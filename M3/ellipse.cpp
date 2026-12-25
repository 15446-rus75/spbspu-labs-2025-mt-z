#include "ellipse.hpp"
#include <cmath>

abramov::Ellipse::Ellipse(double r_x, double r_y, double x, double y, double angle):
  r_x(r_x),
  r_y(r_y),
  x(x),
  y(y),
  angle(angle)
{
  if (r_x <= 0 || r_y <= 0)
  {
    throw std::logic_error("Radius must be positive");
  }
}

std::ostream &abramov::Ellipse::show(std::ostream &out) const noexcept
{
  out << r_x << ' ' << r_y << ' ' << '(' << x << ' ' << y << ')' << ' ' << angle;
  return out;
}

abramov::rectangle_t abramov::Ellipse::frame() const noexcept
{
  double c = std::cos(angle);
  double s = std::sin(angle);
  double dx = std::sqrt(r_x * r_x * c * c + r_y * r_y * s * s);
  double dy = std::sqrt(r_x * r_x * s * s + r_y * r_y * c * c);
  double x1 = x - dx;
  double y1 = y - dy;
  double x2 = x + dx;
  double y2 = y + dy;
  return rectangle_t{ x1, y1, x2, y2 };
}

void abramov::Ellipse::rotate(double rad) noexcept
{
  angle += rad;
}

bool abramov::Ellipse::isPointIn(double x, double y) const noexcept
{
  double cos_a = std::cos(-angle);
  double sin_a = std::sin(-angle);
  double rx = (this->x - x) * cos_a - (this->y - y) * sin_a;
  double ry = (this->x - x) * sin_a + (this->y - y) * cos_a;
  return (rx * rx) / (r_x * r_x) + (ry * ry) / (r_y * r_y) <= 1;
}

char abramov::Ellipse::flag() const noexcept
{
  return 1;
}

std::vector< double > abramov::Ellipse::serialize() const
{
  return std::vector< double >{ r_x, r_y, x, y, angle };
}
