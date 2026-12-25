#include "child.hpp"
#include <poll.h>
#include <chrono>
#include <cstdint>
#include <signal.h>
#include <unistd.h>
#include <sys/signalfd.h>
#include "area.hpp"
#include "message.hpp"
#include "shape_set.hpp"

void abramov::area_processing(int fd_read, int fd_write, long long int seed)
{
  sigset_t s;
  sigemptyset(&s);
  sigaddset(&s, SIGUSR2);
  int sfd = signalfd(-1, &s, 0);
  if (sfd < 0)
  {
    close(fd_read);
    close(fd_write);
    _exit(2);
  }

  while (true)
  {
    pollfd fds[2] = { { fd_read, POLLIN }, { sfd, POLLIN } };
    poll(fds, 2, -1);
    if (fds[1].revents & POLLIN)
    {
      close(sfd);
      close(fd_read);
      close(fd_write);
      _exit(0);
    }
    if (fds[0].revents & POLLIN)
    {
      char *msgptr = nullptr;
      ShapeSet set{};
      if (getMessage(fd_read, &msgptr) < 0)
      {
        close(fd_read);
        close(fd_write);
        _exit(0);
      }
      try
      {
        auto start = std::chrono::high_resolution_clock::now();
        size_t threads;
        size_t tries;
        set = ShapeSet::deserialize(msgptr, threads, tries);
        double area = getSetArea(set, threads, tries, seed);
        set.clear();
        delete[] msgptr;
        msgptr = nullptr;
        size_t count = sizeof(double);
        size_t bytes = 0;
        while (bytes < count)
        {
          if (ssize_t ret = write(fd_write, reinterpret_cast< char* >(&area) + bytes, count - bytes); ret <= 0)
          {
            if (errno == EINTR && ret < 0)
            {
              continue;
            }
            _exit(2);
          }
          else
          {
            bytes += ret;
          }
        }
        count = sizeof(int64_t);
        bytes = 0;
        auto end = std::chrono::high_resolution_clock::now();
        auto raw_time = std::chrono::duration_cast< std::chrono::milliseconds >(end - start).count();
        int64_t time = static_cast< int64_t >(raw_time);
        while (bytes < count)
        {
          if (ssize_t ret = write(fd_write, reinterpret_cast< char* >(&time) + bytes, count - bytes); ret <= 0)
          {
            if (errno == EINTR && ret < 0)
            {
              continue;
            }
            _exit(2);
          }
          else
          {
            bytes += ret;
          }
        }
      }
      catch (const std::exception &)
      {
        set.clear();
        delete[] msgptr;
        _exit(2);
      }
    }
  }
}
