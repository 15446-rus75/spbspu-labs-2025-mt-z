#ifndef SHAPE_SET_HPP
#define SHAPE_SET_HPP

#include <string>
#include <iostream>
#include <unordered_map>
#include "shape.hpp"

namespace abramov
{
  struct ShapeSet
  {
    auto cbegin() const -> decltype(std::declval< const std::unordered_map< std::string, Shape* > >().cbegin());
    auto cend() const -> decltype(std::declval< const std::unordered_map< std::string, Shape* > >().cend());
    void addShape(const std::string &name, Shape *shape);
    Shape *getShape(const std::string &name);
    std::ostream &showSet(std::ostream &out = std::cout) const noexcept;
    rectangle_t frameSet() const;
    bool isPointIn(double x, double y) const noexcept;
    static ShapeSet deserialization(const char *buffer, size_t &threads, size_t &tries);
  private:
    std::unordered_map< std::string, Shape* > shapes;

    void clear() noexcept;
  };
}

#endif
