#include "collection.hpp"
#include <stdexcept>

void abramov::Collection::addSet(const std::string &name, const ShapeSet &set)
{
  if (!sets.insert({ name, set }).second)
  {
    throw std::logic_error("Can not add set");
  }
}

abramov::ShapeSet abramov::Collection::getSet(const std::string &name)
{
  auto it = sets.find(name);
  if (it == sets.end())
  {
    throw std::logic_error("Can not find set");
  }
  return it->second;
}
