#ifndef COMMANDS_HPP
#define COMMANDS_HPP

#include <map>
#include <string>
#include <iostream>
#include <functional>
#include "process.hpp"
#include "collection.hpp"

namespace abramov
{
  using CommandTable = std::map< std::string, std::function< void() > >;

  void getCommands(CommandTable &commands, ShapeCollection &shapes, SetCollection &sets, std::istream &in, std::ostream &out, ProcessManager &man);
}

#endif
