#include "child.hpp"
#include <chrono>
#include <cstdint>
#include <signal.h>
#include <unistd.h>
#include "area.hpp"
#include "message.hpp"
#include "shape_set.hpp"

void abramov::area_processing(int fd_read, int fd_write, long long int seed)
{
  auto start = std::chrono::high_resolution_clock::now();
  char *msgptr = nullptr;
  ShapeSet set{};
  if (getMessage(fd_read, &msgptr) < 0)
  {
    //TODO
    close(fd_read);
    close(fd_write);
    _exit(2);
  }
  try
  {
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
    sigset_t sig;
    int sig_num;
    sigemptyset(&sig);
    sigaddset(&sig, SIGUSR1);
    sigprocmask(SIG_BLOCK, &sig, nullptr);
    sigwait(&sig, &sig_num);
  }
  catch (const std::exception &)
  {
    //TODO
    set.clear();
    delete[] msgptr;
    _exit(2);
  }
}
