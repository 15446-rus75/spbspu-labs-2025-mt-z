#include <chrono>
#include <limits>
#include <thread>
#include <iostream>
#include "area.hpp"
#include "commands.hpp"
#include "message.hpp"
#include "process.hpp"

int main(int argc, char **argv)
{
  using namespace abramov;

  if (argc == 4)
  {
    std::this_thread::sleep_for(std::chrono::seconds(10));
    int fd_read = std::atoi(argv[1]);
    int fd_write = std::atoi(argv[2]);
    long long int seed = std::atoll(argv[3]);
    char *msgptr = nullptr;
    ShapeSet set{};
    if (getMessage(fd_read, &msgptr) < 0)
    {
      //TODO
      return 2;
    }
    try
    {
      size_t threads;
      size_t tries;
      set = ShapeSet::deserialize(msgptr, threads, tries);
      double area = getSetArea(set, threads, tries, seed);
      std::cout << area << '\n';
      set.clear();
      delete[] msgptr;
      return 0;
    }
    catch (const std::exception &)
    {
      //TODO
      set.clear();
      delete[] msgptr;
      return 2;
    }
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
