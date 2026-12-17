#include "ioutils.hpp"
#include "circle.hpp"

void abramov::circle(ShapeCollection &shapes, std::istream &in)
{
  std::string name;
  in >> name;
  double r;
  double x;
  double y;
  in >> r >> x >> y;
  if (in)
  {
    throw std::logic_error("Invalid circle");
  }
  Circle *circ = new Circle(r, x, y);
  try
  {
    shapes.addShape(name, circ);
  }
  catch (...)
  {
    delete circ;
    throw;
  }
}

void abramov::set(ShapeCollection &shapes, SetCollection &sets, std::istream &in)
{
  std::string name;
  in >> name;
  int size = 0;
  in >> size;
  if (size <= 0)
  {
    throw std::logic_error("Invalid set size");
  }
  if (!in)
  {
    throw std::logic_error("Input error");
  }
  ShapeSet set{};
  for (size_t i = 0; i < static_cast< size_t >(size); ++i)
  {
    std::string shape_name;
    in >> shape_name;
    set.addShape(shape_name, shapes.getShape(shape_name));
  }
  if (!in)
  {
    throw std::logic_error("Invalid input");
  }
  sets.addSet(name, set);
}

void abramov::show(ShapeCollection &shapes, std::istream &in, std::ostream &out)
{
  std::string name;
  in >> name;
  if (!in)
  {
    throw std::logic_error("Invalid input");
  }
  Shape *shape = shapes.getShape(name);
  if (!shape)
  {
    throw std::logic_error("There is no such shape");
  }
  shape->show(out);
  out << '\n';
}

void abramov::showset(SetCollection &sets, std::istream &in, std::ostream &out)
{
  std::string name;
  in >> name;
  if (!in)
  {
    throw std::logic_error("Invalid input");
  }
  ShapeSet set = sets.getSet(name);
  set.showSet(out);
}

void abramov::frame(ShapeCollection &shapes, std::istream &in, std::ostream &out)
{
  std::string name;
  in >> name;
  if (!in)
  {
    throw std::logic_error("Invalid input");
  }
  Shape *shape = shapes.getShape(name);
  if (!shape)
  {
    throw std::logic_error("There is no such shape");
  }
  rectangle_t rect = shape->frame();
  out << rect << '\n';
}

void abramov::frameset(SetCollection &sets, std::istream &in, std::ostream &out)
{
  std::string name;
  in >> name;
  if (!in)
  {
    throw std::logic_error("Invalid input");
  }
  ShapeSet set = sets.getSet(name);
  rectangle_t rect = set.frameSet();
  out << rect << '\n';
}
