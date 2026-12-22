#include "collection.hpp"
#include <stdexcept>

abramov::ShapeCollection::~ShapeCollection() noexcept
{
  for (auto it = shapes.begin(); it != shapes.end(); ++it)
  {
    delete it->second;
  }
}

void abramov::ShapeCollection::addShape(const std::string &name, Shape *shape)
{
  if (!shape)
  {
    throw std::logic_error("Null shape");
  }
  if (!shapes.insert({ name, shape }).second)
  {
    throw std::logic_error("Can not add shape");
  }
}

abramov::Shape *abramov::ShapeCollection::getShape(const std::string &name)
{
  auto it = shapes.find(name);
  if (it == shapes.end())
  {
    return nullptr;
  }
  return it->second;
}

void abramov::SetCollection::addSet(const std::string &name, const ShapeSet &set)
{
  if (!sets.insert({ name, set }).second)
  {
    throw std::logic_error("Can not add set");
  }
}

abramov::ShapeSet &abramov::SetCollection::getSet(const std::string &name)
{
  auto it = sets.find(name);
  if (it == sets.end())
  {
    throw std::logic_error("Can not find set");
  }
  return it->second;
}

bool abramov::SetCollection::find(const std::string &name) const
{
  if (sets.find(name) == sets.end())
  {
    return false;
  }
  return true;
}
