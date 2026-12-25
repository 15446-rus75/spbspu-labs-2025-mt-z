#include <limits>
#include <signal.h>
#include <iostream>
#include "area.hpp"
#include "child.hpp"
#include "message.hpp"
#include "process.hpp"
#include "commands.hpp"

int main(int argc, char **argv)
{
  using namespace abramov;

  if (argc == 4)
  {
    sigset_t set;
    sigemptyset(&set);
    sigaddset(&set, SIGUSR2);
    sigprocmask(SIG_BLOCK, &set, nullptr);

    int fd_read = std::atoi(argv[1]);
    int fd_write = std::atoi(argv[2]);
    if (fd_read == 0 || fd_write == 0)
    {
      return 2;
    }
    long long int seed = std::atoll(argv[3]);
    area_processing(fd_read, fd_write, seed);
    close(fd_read);
    close(fd_write);
    return 0;
  }

  signal(SIGPIPE, SIG_IGN);

  ShapeCollection shapes{};
  SetCollection sets{};
  CommandTable commands{};
  ProcessManager manager(sets);
  getCommands(commands, shapes, sets, std::cin, std::cout, manager);
  std::string command;

  while (std::cin >> command)
  {
    try
    {
      commands.at(command)();
    }
    catch (const std::exception &e)
    {
      std::cerr << e.what() << '\n';
      std::cin.clear();
      std::cin.ignore(std::numeric_limits< std::streamsize >::max(), '\n');
    }
  }
}
