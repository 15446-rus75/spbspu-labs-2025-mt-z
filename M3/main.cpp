#include <limits>
#include <iostream>
#include "area.hpp"
#include "child.hpp"
#include "commands.hpp"
#include "message.hpp"
#include "process.hpp"

int main(int argc, char **argv)
{
  using namespace abramov;

  if (argc == 4)
  {
    int fd_read = std::atoi(argv[1]);
    int fd_write = std::atoi(argv[2]);
    long long int seed = std::atoll(argv[3]);
    area_processing(fd_read, fd_write, seed);
    close(fd_read);
    close(fd_write);
    return 0;
  }

  ShapeCollection shapes{};
  SetCollection sets{};
  CommandTable commands{};
  ProcessManager manager(sets);
  getCommands(commands, shapes, sets, std::cin, std::cout, manager);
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
