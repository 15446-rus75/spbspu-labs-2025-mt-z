#include "message.hpp"
#include <cerrno>
#include <cstdint>
#include <cstring>
#include <unistd.h>

ssize_t abramov::sendMessage(int fd, const char *msgptr)
{
  if (!msgptr)
  {
    return -1;
  }

  uint64_t count = 0;
  memcpy(&count, msgptr, sizeof(uint64_t));
  if (count < 32)
  {
    return -1;
  }

  size_t bytes = 0;
  while (bytes < count)
  {
    if (ssize_t ret = write(fd, msgptr + bytes, count - bytes); ret <= 0)
    {
      if (errno == EINTR && ret < 0)
      {
        continue;
      }
      return -1;
    }
    else
    {
      bytes += ret;
    }
  }
  return static_cast< ssize_t >(bytes);
}

ssize_t abramov::getMessage(int fd, char **msgptr)
{
  if (!msgptr)
  {
    return -1;
  }

  uint64_t count = 0;
  size_t bytes = 0;
  while (bytes < sizeof(uint64_t))
  {
    if (ssize_t ret = read(fd, reinterpret_cast< char* >(&count) + bytes, sizeof(count) - bytes); ret <= 0)
    {
      if (errno == EINTR && ret < 0)
      {
        continue;
      }
      return -1;
    }
    else
    {
      bytes += ret;
    }
  }

  if (count < 32)
  {
    return -1;
  }

  char *buf = new char[count];
  memcpy(buf, &count, sizeof(uint64_t));
  while (bytes < count)
  {
    if (ssize_t ret = read(fd, buf + bytes, count - bytes); ret <= 0)
    {
      if (errno == EINTR && ret < 0)
      {
        continue;
      }
      delete[] buf;
      return -1;
    }
    else
    {
      bytes += ret;
    }
  }

  *msgptr = buf;
  return static_cast< ssize_t >(bytes);
}
