#ifndef PROCESS_HPP
#define PROCESS_HPP

#include <chrono>
#include <sys/types.h>
#include <unordered_map>
#include "collection.hpp"

namespace abramov
{
  struct process_t
  {
    pid_t pid;
    long long int seed;
    std::string calc_name;
    std::string set_name;
    size_t threads;
    size_t tries;
    int pipe_fds_write_read[2];
    int pipe_fds_read_write[2];
    std::chrono::milliseconds time;
    double area;
    bool busy;
  };

  struct process_status_t
  {
    std::string proc_name = {};
    std::chrono::milliseconds time = {};
    double area = 0.0;
    bool ready = false;
  };

  struct ProcessManager
  {
    ProcessManager(SetCollection &sets);
    ~ProcessManager() noexcept;
    void spawnProcess(const std::string &proc_name, long long int seed);
    void sendCalc(const std::string &proc_name, const std::string &calc_name, const std::string &set_name, size_t threads, size_t tries);
    process_status_t getStatus(const std::string &calc_name);
    process_status_t waitProcess(const std::string &calc_name);
    process_status_t timeoutProcess(const std::string &calc_name, std::chrono::milliseconds time);
    void killProcess(const std::string &proc_name);
  private:
    std::unordered_map< std::string, process_t > processes;
    std::unordered_map< std::string, std::string > calcs;
    SetCollection &sets;
  };
}

#endif
