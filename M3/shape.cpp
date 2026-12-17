#include "shape.hpp"

std::ostream &abramov::operator<<(std::ostream &out, const rectangle_t &rect)
{
  out << '(' << rect.x1 << ' ' << rect.y1 << ')' << ' ' << '(' << rect.x2 << ' ' << rect.y2 << ')';
  return out;
}
