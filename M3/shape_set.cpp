#include "shape_set.hpp"
#include <vector>
#include <algorithm>

auto abramov::ShapeSet::cbegin() const -> decltype(std::declval< const std::unordered_map< std::string, Shape* > >().cbegin())
{
  return shapes.cbegin();
}

auto abramov::ShapeSet::cend() const -> decltype(std::declval< const std::unordered_map< std::string, Shape* > >().cend())
{
  return shapes.cend();
}

void abramov::ShapeSet::addShape(const std::string &name, Shape *shape)
{
  if (!shapes.insert({ name, shape }).second)
  {
    throw std::logic_error("Can not add shape to set");
  }
}

abramov::Shape *abramov::ShapeSet::getShape(const std::string &name)
{
  auto it = shapes.find(name);
  if (it == shapes.end())
  {
    return nullptr;
  }
  return it->second;
}

std::ostream &abramov::ShapeSet::showSet(std::ostream &out) const noexcept
{
  for (auto it = shapes.begin(); it != shapes.end(); ++it)
  {
    it->second->show(out);
    out << '\n';
  }
  return out;
}

abramov::rectangle_t abramov::ShapeSet::frameSet() const
{
  std::vector< double > x1s;
  std::vector< double > y1s;
  std::vector< double > x2s;
  std::vector< double > y2s;
  const size_t size = shapes.size();
  x1s.reserve(size);
  y1s.reserve(size);
  x2s.reserve(size);
  y2s.reserve(size);
  for (auto it = shapes.begin(); it != shapes.end(); ++it)
  {
    rectangle_t rect = it->second->frame();
    x1s.push_back(rect.x1);
    y1s.push_back(rect.y1);
    x2s.push_back(rect.x2);
    y2s.push_back(rect.y2);
  }
  std::sort(x1s.begin(), x1s.end());
  std::sort(y1s.begin(), y1s.end());
  std::sort(x2s.begin(), x2s.end());
  std::sort(y2s.begin(), y2s.end());
  double x1 = x1s[0];
  double y1 = y1s[0];
  double x2 = x2s[x2s.size() - 1];
  double y2 = y2s[y2s.size() - 1];
  return rectangle_t{ x1, y1, x2, y2 };
}

bool abramov::ShapeSet::isPointIn(double x, double y) const noexcept
{
  for (auto it = shapes.begin(); it != shapes.end(); ++it)
  {
    if (it->second->isPointIn(x, y))
    {
      return true;
    }
  }
  return false;
}
