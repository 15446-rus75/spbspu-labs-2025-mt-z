#ifndef PROCESS_HPP
#define PROCESS_HPP

#include <chrono>
#include "collection.hpp"

namespace abramov
{
  struct process_t
  {
    long long int seed;
    std::string calc_name;
    std::string set_name;
    size_t threads;
    size_t tries;
    int pipe_fds[2];
    std::chrono::milliseconds time;
    double area;
  };

  struct ProcessManager
  {
    ProcessManager(SetCollection &sets);
    void spawnProcess(const std::string &proc_name, long long int seed);
    void startCalc(const std::string &proc_name, const std::string &calc_name, const std::string &set_name, size_t threads, size_t tries);
    void getStatus(const std::string &calc_name);
    void waitProcess(const std::string &calc_name);
    void timeoutProcess(const std::string &calc_name, std::chrono::milliseconds time);
    void killProcess(const std::string &proc_name);
  private:
    std::unordered_map< std::string, process_t > processes;
    SetCollection &sets;
  };
}

#endif
