#ifndef IOUTILS_HPP
#define IOUTILS_HPP

#include <iostream>
#include "process.hpp"
#include "collection.hpp"

namespace abramov
{
  void circle(ShapeCollection &shapes, std::istream &in = std::cin);
  void set(ShapeCollection &shapes, SetCollection &sets, std::istream &in = std::cin);
  void show(ShapeCollection &shapes, std::istream &in = std::cin, std::ostream &out = std::cout);
  void showset(SetCollection &sets, std::istream &in = std::cin, std::ostream &out = std::cout);
  void frame(ShapeCollection &shapes, std::istream &in = std::cin, std::ostream &out = std::cout);
  void frameset(SetCollection &sets, std::istream &in = std::cin, std::ostream &out = std::cout);
  void ellipse(ShapeCollection &shapes, std::istream &in = std::cin);
  void rotate(ShapeCollection &shapes, std::istream &in = std::cin);
  void spawn(ProcessManager &man, std::istream &in = std::cin);
  void area_on(ProcessManager &man, std::istream &in = std::cin);
  void status(ProcessManager &man, std::istream &in = std::cin, std::ostream &out = std::cout);
  void wait(ProcessManager &man, std::istream &in = std::cin, std::ostream &out = std::cout);
  void timeout(ProcessManager &man, std::istream &in = std::cin, std::ostream &out = std::cout);
  void kill(ProcessManager &man, std::istream &in = std::cin);
}

#endif
