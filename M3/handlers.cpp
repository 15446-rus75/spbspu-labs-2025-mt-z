#include "handlers.hpp"
#include <stdexcept>

void abramov::set_handlers()
{
  struct sigaction normal;
  struct sigaction critical;
  normal.sa_handler = normal_handler;
  critical.sa_handler = critical_handler;
  sigemptyset(&(normal.sa_mask));
  sigaddset(&(normal.sa_mask), SIGUSR1);
  sigemptyset(&(critical.sa_mask));
  sigaddset(&(critical.sa_mask), SIGUSR2);
  normal.sa_flags = 0;
  critical.sa_flags = 0;

  if ((sigaction(SIGUSR1, &normal, NULL) < 0) || (sigaction(SIGUSR2, &critical, NULL) < 0))
  {
    throw std::runtime_error("Can not set handlers");
  }
}

void abramov::normal_handler(int sig)
{
}

void abramov::critical_handler(int sig)
{
  _exit(2);
}
