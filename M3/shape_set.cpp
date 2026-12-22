#include "shape_set.hpp"
#include <vector>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include "circle.hpp"
#include "ellipse.hpp"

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
  if (!shape)
  {
    throw std::logic_error("Null shape");
  }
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
  if (shapes.empty())
  {
    throw std::logic_error("Set is empty");
  }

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

abramov::ShapeSet abramov::ShapeSet::deserialize(const char *buffer, size_t &threads, size_t &tries)
{
  if (!buffer)
  {
    throw std::logic_error("Null buffer");
  }
  uint64_t buff_size = 0;
  uint64_t off = 0;
  memcpy(&buff_size, buffer, sizeof(uint64_t));
  off += sizeof(uint64_t);
  if (buff_size < 32)
  {
    throw std::logic_error("Invalid buffer");
  }
  uint64_t count = 0;
  memcpy(&count, buffer + off, sizeof(uint64_t));
  off += sizeof(uint64_t);

  ShapeSet set{};
  for (uint64_t i = 0; i < count; ++i)
  {
    char flag;
    memcpy(&flag, buffer + off, sizeof(char));
    off += sizeof(char);
    if (flag == 0)
    {
      double r;
      double x;
      double y;
      memcpy(&r, buffer + off, sizeof(double));
      off += sizeof(double);
      memcpy(&x, buffer + off, sizeof(double));
      off += sizeof(double);
      memcpy(&y, buffer + off, sizeof(double));
      off += sizeof(double);
      Circle *circ = nullptr;
      try
      {
        circ = new Circle(r, x, y);
      }
      catch (const std::exception &)
      {
        set.clear();
        throw;
      }
      try
      {
        set.addShape(std::to_string(i), circ);
      }
      catch (const std::exception &)
      {
        delete circ;
        set.clear();
        throw;
      }
    }
    else
    {
      double r_x;
      double r_y;
      double x;
      double y;
      double angle;
      memcpy(&r_x, buffer + off, sizeof(double));
      off += sizeof(double);
      memcpy(&r_y, buffer + off, sizeof(double));
      off += sizeof(double);
      memcpy(&x, buffer + off, sizeof(double));
      off += sizeof(double);
      memcpy(&y, buffer + off, sizeof(double));
      off += sizeof(double);
      memcpy(&angle, buffer + off, sizeof(double));
      off += sizeof(double);
      Ellipse *el = nullptr;
      try
      {
        el = new Ellipse(r_x, r_y, x, y, angle);
      }
      catch (const std::exception &)
      {
        set.clear();
        throw;
      }
      try
      {
        set.addShape(std::to_string(i), el);
      }
      catch (const std::exception &)
      {
        set.clear();
        delete el;
        throw;
      }
    }
  }
  memcpy(&threads, buffer + off, sizeof(size_t));
  off += sizeof(size_t);
  memcpy(&tries, buffer + off, sizeof(size_t));
  return set;
}

void abramov::ShapeSet::clear() noexcept
{
  for (auto it = cbegin(); it != cend(); ++it)
  {
    delete it->second;
  }
  shapes.clear();
}
