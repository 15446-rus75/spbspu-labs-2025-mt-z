#include <fstream>
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include "llist.hpp"
#include "message.hpp"


int main()
{
  using namespace abramov;

  int pipe_fds[2];
  if (pipe(pipe_fds) < 0)
  {
    std::cerr << "Pipe creation failed" << '\n';
    return 2;
  }

  pid_t pid = fork();
  if (pid < 0)
  {
    close(pipe_fds[0]);
    close(pipe_fds[1]);
    std::cerr << "Fork failed" << '\n';
    return 2;
  }
  else if (pid == 0)
  {
    close(pipe_fds[1]);
    char *msgptr = nullptr;
    if (getMessage(pipe_fds[0], &msgptr) < 0)
    {
      close(pipe_fds[0]);
      std::cerr << "Failed to get msg" << '\n';
      return 2;
    }
    close(pipe_fds[0]);
    LList< int > list = LList< int >::deserialize(msgptr);
    std::ofstream f("read.txt");
    list.print(f);
    delete[] msgptr;
    return 0;
  }
  else
  {
    close(pipe_fds[0]);
    LList< int > list{};
    for (int i = 0; i < 10; ++i)
    {
      list.append(i);
    }
    list.link(1, 5);
    list.link(2, 4);
    list.link(9, 1);
    list.link(7, 3);
    list.link(8, 8);
    char *list_ptr = list.serialize();
    if (sendMessage(pipe_fds[1], list_ptr) < 0)
    {
      close(pipe_fds[1]);
      std::cerr << "Failed to send msg" << '\n';
      delete[] list_ptr;
      return 2;
    }
    close(pipe_fds[1]);
    std::ofstream f("write.txt");
    list.print(f);
    delete[] list_ptr;
    if (waitpid(pid, nullptr, 0) < 0)
    {
      std::cerr << "Incorrect process termination" << '\n';
      return 2;
    }
    return 0;
  }
}
