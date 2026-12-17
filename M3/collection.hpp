#ifndef COLLECTION_HPP
#define COLLECTION_HPP

#include <string>
#include <unordered_map>
#include "shape_set.hpp"

namespace abramov
{
  struct Collection
  {
    void addSet(const std::string &name, const ShapeSet &set);
    ShapeSet getSet(const std::string &name);
  private:
    std::unordered_map< std::string, ShapeSet > sets;
  };
}

#endif
