#include "ioutils.hpp"
#include "circle.hpp"
#include "ellipse.hpp"

void abramov::circle(ShapeCollection &shapes, std::istream &in)
{
  std::string name;
  in >> name;
  double r;
  double x;
  double y;
  in >> r >> x >> y;
  if (!in)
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
    Shape *ptr = shapes.getShape(shape_name);
    if (!ptr)
    {
      throw std::logic_error("There is no such shape");
    }
    set.addShape(shape_name, ptr);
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
  ShapeSet &set = sets.getSet(name);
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
  ShapeSet &set = sets.getSet(name);
  rectangle_t rect = set.frameSet();
  out << rect << '\n';
}

void abramov::ellipse(ShapeCollection &shapes, std::istream &in)
{
  std::string name;
  in >> name;
  double r_x;
  double r_y;
  double x;
  double y;
  in >> r_x >> r_y >> x >> y;
  if (!in)
  {
    throw std::logic_error("Invalid ellipse");
  }
  Ellipse *el = new Ellipse(r_x, r_y, x, y);
  try
  {
    shapes.addShape(name, el);
  }
  catch (...)
  {
    delete el;
    throw;
  }
}

void abramov::rotate(ShapeCollection &shapes, std::istream &in)
{
  std::string name;
  double ksi;
  in >> name >> ksi;
  if (!in)
  {
    throw std::logic_error("Invalid input");
  }
  Shape *shape = shapes.getShape(name);
  if (!shape)
  {
    throw std::logic_error("There is no such shape");
  }
  shape->rotate(ksi);
}

void abramov::spawn(ProcessManager &man, std::istream &in)
{
  std::string name;
  long long int seed;
  in >> name >> seed;
  if (!in)
  {
    throw std::logic_error("Invalid input");
  }
  if (seed <= 0)
  {
    throw std::logic_error("Seed must be positive");
  }
  man.spawnProcess(name, seed);
}

void abramov::area_on(ProcessManager &man, std::istream &in)
{
  std::string proc_name;
  std::string calc_name;
  std::string set_name;
  size_t threads;
  size_t tries;
  in >> proc_name >> calc_name >> set_name >> threads >> tries;
  if (!in)
  {
    throw std::logic_error("Invalid input");
  }
  man.sendCalc(proc_name, calc_name, set_name, threads, tries);
}

void abramov::status(ProcessManager &man, std::istream &in, std::ostream &out)
{
  std::string name;
  in >> name;
  if (!in)
  {
    throw std::logic_error("Invalid input");
  }
  process_status_t res = man.getStatus(name);
  if (!res.ready)
  {
    out << res.proc_name << " <IN PROGRESS>" << '\n';
  }
  else
  {
    out << res.proc_name << ' ' << res.time << ' ' << res.area << '\n';
  }
}

void abramov::wait(ProcessManager &man, std::istream &in, std::ostream &out)
{
  std::string name;
  in >> name;
  if (!in)
  {
    throw std::logic_error("Invalid input");
  }
  process_status_t res = man.waitProcess(name);
  out << res.proc_name << ' ' << res.time << ' ' << res.area << '\n';
}

void abramov::timeout(ProcessManager &man, std::istream &in, std::ostream &out)
{
  std::string name;
  std::chrono::milliseconds time{};
  long long int t;
  in >> name >> t;
  if (!in)
  {
    throw std::logic_error("Invalid input");
  }
  if (t < 0)
  {
    throw std::logic_error("Time must be non-negative");
  }
  time = std::chrono::milliseconds(t);
  process_status_t res = man.timeoutProcess(name, time);
  if (!res.ready)
  {
    out << res.proc_name << " <IN PROGRESS>" << '\n';
  }
  else
  {
    out << res.proc_name << ' ' << res.time << ' ' << res.area << '\n';
  }
}

void abramov::kill(ProcessManager &man, std::istream &in)
{
  std::string name;
  in >> name;
  if (!in)
  {
    throw std::logic_error("Invalid input");
  }
  man.killProcess(name);
}
