#ifndef HANDLERS_HPP
#define HANDLERS_HPP

#include <signal.h>

namespace abramov
{
  void set_handlers();
  void normal_handler(int sig);
  void critical_handler(int sig);
}

#endif
