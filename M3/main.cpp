#include <limits>
#include <iostream>
#include "commands.hpp"
#include "process.hpp"

int main(int argc, char **argv)
{
  using namespace abramov;

  if (argc > 1)
  {}

  ShapeCollection shapes{};
  SetCollection sets{};
  CommandTable commands{};
  getCommands(commands, shapes, sets, std::cin, std::cout);
  std::string command;

  while (!(std::cin >> command).eof())
  {
    try
    {
      commands.at(command)();
    }
    catch (std::exception &e)
    {
      std::cout << e.what() << '\n';
      std::cin.clear();
      std::cin.ignore(std::numeric_limits< std::streamsize >::max(), '\n');
    }
  }
}
