#ifndef MESSAGE_HPP
#define MESSAGE_HPP

#include <cstddef>
#include <sys/types.h>

namespace abramov
{
  ssize_t sendMessage(int fd, const char *msgptr);
  ssize_t getMessage(int fd, char **msgptr);
}

#endif
