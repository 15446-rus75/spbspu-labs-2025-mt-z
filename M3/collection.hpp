#ifndef COLLECTION_HPP
#define COLLECTION_HPP

#include <string>
#include <unordered_map>
#include "shape_set.hpp"

namespace abramov
{
  struct ShapeCollection
  {
    void addShape(const std::string &name, Shape *shape);
    Shape *getShape(const std::string &name);
    ~ShapeCollection() noexcept;
  private:
    std::unordered_map< std::string, Shape* > shapes;
  };

  struct SetCollection
  {
    void addSet(const std::string &name, const ShapeSet &set);
    ShapeSet &getSet(const std::string &name);
    bool find(const std::string &name) const;
  private:
    std::unordered_map< std::string, ShapeSet > sets;
  };
}

#endif
