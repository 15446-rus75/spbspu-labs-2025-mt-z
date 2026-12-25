#include "process.hpp"
#include <poll.h>
#include <cstring>
#include <charconv>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>
#include "message.hpp"

abramov::ProcessManager::ProcessManager(SetCollection &sets):
  sets(sets)
{
  reader = std::thread([this]{ reader_loop(); });
}

abramov::ProcessManager::~ProcessManager() noexcept
{
  stop_reader.store(true);
  if (reader.joinable())
  {
    reader.join();
  }
  for (auto it = processes.begin(); it != processes.end(); ++it)
  {
    pid_t pid = it->second.pid;
    kill(pid, SIGKILL);
    waitpid(pid, nullptr, 0);
    close(it->second.pipe_fds_write_read[1]);
    close(it->second.pipe_fds_read_write[0]);
  }
}

void abramov::ProcessManager::spawnProcess(const std::string &proc_name, long long int seed)
{
  if (processes.find(proc_name) != processes.end())
  {
    throw std::logic_error("Process already exist");
  }

  struct process_t proc_info{};
  int pipe_fds_write_read[2];
  int pipe_fds_read_write[2];
  if (pipe(pipe_fds_write_read) < 0)
  {
    throw std::logic_error("Can not create pipe");
  }
  if (pipe(pipe_fds_read_write) < 0)
  {
    close(pipe_fds_write_read[0]);
    close(pipe_fds_write_read[1]);
    throw std::logic_error("Can not create pipe");
  }

  char buff1[11];
  char buff2[11];
  char buff3[20];

  auto res = std::to_chars(buff1, buff1 + 9, pipe_fds_write_read[0]);
  if (res.ec != std::errc{})
  {
    close(pipe_fds_write_read[0]);
    close(pipe_fds_write_read[1]);
    close(pipe_fds_read_write[0]);
    close(pipe_fds_read_write[1]);
    throw std::logic_error("Can not create argv");
  }
  *(res.ptr) = '\0';

  res = std::to_chars(buff2, buff2 + 9, pipe_fds_read_write[1]);
  if (res.ec != std::errc{})
  {
    close(pipe_fds_write_read[0]);
    close(pipe_fds_write_read[1]);
    close(pipe_fds_read_write[0]);
    close(pipe_fds_read_write[1]);
    throw std::logic_error("Can not create argv");
  }
  *(res.ptr) = '\0';

  res = std::to_chars(buff3, buff3 + 19, seed);
  if (res.ec != std::errc{})
  {
    close(pipe_fds_write_read[0]);
    close(pipe_fds_write_read[1]);
    close(pipe_fds_read_write[0]);
    close(pipe_fds_read_write[1]);
    throw std::logic_error("Can not create argv");
  }
  *(res.ptr) = '\0';

  pid_t pid = fork();
  if (pid < 0)
  {
    close(pipe_fds_write_read[0]);
    close(pipe_fds_write_read[1]);
    close(pipe_fds_read_write[0]);
    close(pipe_fds_read_write[1]);
    throw std::logic_error("Can not create process");
  }
  else if (pid == 0)
  {
    close(pipe_fds_write_read[1]);
    close(pipe_fds_read_write[0]);
    execl("./program", "./program", buff1, buff2, buff3, NULL);
    _exit(2);
  }
  else
  {
    close(pipe_fds_write_read[0]);
    close(pipe_fds_read_write[1]);

    proc_info.pid = pid;
    proc_info.seed = seed;
    proc_info.pipe_fds_write_read[0] = -1;
    proc_info.pipe_fds_write_read[1] = pipe_fds_write_read[1];
    proc_info.pipe_fds_read_write[0] = pipe_fds_read_write[0];
    proc_info.pipe_fds_read_write[1] = -1;
    proc_info.state = ProcState::Idle;
  }
  if (!processes.insert({ proc_name, proc_info }).second)
  {
    kill(pid, SIGUSR2);
    throw std::logic_error("Unexpected error while spawn process");
  }
}

void abramov::ProcessManager::sendCalc(const std::string &proc_name, const std::string &calc_name, const std::string &set_name, size_t threads, size_t tries)
{
  if (processes.find(proc_name) == processes.end() || !(sets.find(set_name)))
  {
    throw std::logic_error("Incorrect proc or set name");
  }
  if (calcs.find(calc_name) != calcs.end())
  {
    throw std::logic_error("Calculation already exist");
  }
  if (processes.find(proc_name)->second.state == ProcState::Busy)
  {
    //TODO
  }

  uint64_t buff_size = sizeof(uint64_t) * 2;
  ShapeSet &set = sets.getSet(set_name);
  uint64_t count = 0;
  for (auto it = set.cbegin(); it != set.cend(); ++it)
  {
    ++count;
    char flag = it->second->flag();
    if (flag == 0)
    {
      buff_size += 3 * sizeof(double);
    }
    else if (flag == 1)
    {
      buff_size += 5 * sizeof(double);
    }
  }
  buff_size += count;
  buff_size += 2 * sizeof(size_t);

  char *buffer = new char[buff_size];
  uint64_t off = 0;
  memcpy(buffer, &buff_size, sizeof(uint64_t));
  off += sizeof(uint64_t);
  memcpy(buffer + off, &count, sizeof(uint64_t));
  off += sizeof(uint64_t);

  try
  {
    for (auto it = set.cbegin(); it != set.cend(); ++it)
    {
      char flag = it->second->flag();
      memcpy(buffer + off, &flag, sizeof(char));
      off += sizeof(char);
      std::vector< double > params = it->second->serialize();
      for (size_t i = 0; i < params.size(); ++i)
      {
        memcpy(buffer + off, &params[i], sizeof(double));
        off += sizeof(double);
      }
    }
  }
  catch (const std::exception &)
  {
    delete[] buffer;
    throw;
  }

  memcpy(buffer + off, &threads, sizeof(size_t));
  off += sizeof(size_t);
  memcpy(buffer + off, &tries, sizeof(size_t));
  process_t &info = processes.find(proc_name)->second;
  int fd = info.pipe_fds_write_read[1];
  pid_t pid = info.pid;
  if (sendMessage(fd, buffer) < 0)
  {
    delete[] buffer;
    close(info.pipe_fds_write_read[0]);
    close(info.pipe_fds_write_read[1]);
    close(info.pipe_fds_read_write[0]);
    close(info.pipe_fds_read_write[1]);
    kill(pid, SIGUSR2);
    throw std::logic_error("Error while sending data");
  }
  calcs.insert({ calc_name, proc_name });
  info.current_calc = calc_name;
  info.set_name = set_name;
  info.threads = threads;
  info.tries = tries;
  info.state = ProcState::Busy;
  delete[] buffer;
}

abramov::process_status_t abramov::ProcessManager::getStatus(const std::string &calc_name)
{
  return timeoutProcess(calc_name, std::chrono::milliseconds(0));
}

abramov::process_status_t abramov::ProcessManager::waitProcess(const std::string &calc_name)
{
  auto it = calcs.find(calc_name);
  if (it == calcs.end())
  {
    throw std::logic_error("There is no such calculation");
  }
  process_t &info = processes.find(it->second)->second;
  int fd = info.pipe_fds_read_write[0];
  size_t count = sizeof(double) + sizeof(int64_t);
  char buffer[count];
  size_t bytes = 0;
  while (bytes < count)
  {
    if (ssize_t ret = read(fd, buffer + bytes, count - bytes); ret <= 0)
    {
      if (errno == EINTR && ret < 0)
      {
        continue;
      }
      throw std::runtime_error("Unexpected error");
    }
    else
    {
      bytes += ret;
    }
  }
  kill(info.pid, SIGUSR1);
  waitpid(info.pid, nullptr, 0);
  double area;
  memcpy(&area, buffer, sizeof(double));
  int64_t time;
  memcpy(&time, buffer + sizeof(double), sizeof(int64_t));
  process_status_t res{};
  res.proc_name = it->second;
  res.time = static_cast< std::chrono::milliseconds >(time);
  res.area = area;
  res.ready = true;
  info.state = ProcState::Idle;
  return res;
}

abramov::process_status_t abramov::ProcessManager::timeoutProcess(const std::string &calc_name, std::chrono::milliseconds time)
{
  auto it = calcs.find(calc_name);
  if (it == calcs.end())
  {
    throw std::logic_error("There is no such calculation");
  }
  process_t &info = processes.find(it->second)->second;
  int fd = info.pipe_fds_read_write[0];
  struct pollfd pfd;
  pfd.fd = fd;
  pfd.events = POLLIN;
  pfd.revents = 0;
  int ret;
  do
  {
    ret = poll(&pfd, 1, static_cast< int >(time.count()));
  } while (ret < 0 && errno == EINTR);
  if (ret < 0)
  {
    throw std::runtime_error("Unexpected error");
  }
  else if (ret == 0)
  {
    process_status_t info;
    info.proc_name = it->second;
    info.time = std::chrono::milliseconds{};
    info.area = 0;
    info.ready = false;
    return info;
  }
  else
  {
    if (pfd.revents & POLLHUP)
    {
      throw std::runtime_error("Unexpected error");
    }
    if (pfd.revents & (POLLIN | POLLRDNORM))
    {
      return waitProcess(calc_name);
    }
  }
  return process_status_t{ .proc_name = it->second, .ready = false };
}

void abramov::ProcessManager::killProcess(const std::string &proc_name)
{
  auto it = processes.find(proc_name);
  if (it == processes.end())
  {
    throw std::logic_error("There is no such process");
  }
  process_t &info = it->second;
  close(info.pipe_fds_write_read[1]);
  close(info.pipe_fds_read_write[0]);
  calcs.erase(info.current_calc);
  processes.erase(it);
  pid_t pid = info.pid;
  //TODO
  kill(pid, SIGUSR2);
  waitpid(pid, nullptr, 0);
}

void abramov::ProcessManager::reader_loop()
{
  std::lock_guard guard(mtx);
  while (!stop_reader.load())
  {
    for (auto it = processes.begin(); it != processes.end(); ++it)
    {
      int fd = it->second.pipe_fds_read_write[0];
      if (fd >= 0)
      {
        struct pollfd pfd;
        pfd.fd = fd;
        pfd.events = POLLIN;
        pfd.revents = 0;
        int ret = poll(&pfd, 1, 100);
        if (pfd.revents & POLLHUP)
        {
          handle_dead(it->first);
        }
        else if (pfd.revents & POLLIN)
        {
          handle_reader(it->first);
        }
      }
    }
  }
}

void abramov::ProcessManager::handle_reader(const std::string &proc_name)
{
}

void abramov::ProcessManager::handle_dead(const std::string &proc_name)
{
}
