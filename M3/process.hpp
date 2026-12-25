#ifndef PROCESS_HPP
#define PROCESS_HPP

#include <deque>
#include <mutex>
#include <atomic>
#include <chrono>
#include <thread>
#include <vector>
#include <sys/types.h>
#include <unordered_map>
#include <condition_variable>
#include "collection.hpp"

namespace abramov
{
  enum class CalcState
  {
    Running = 0,
    Done = 1,
    Canceled = 2
  };

  enum class ProcState
  {
    Idle = 0,
    Busy = 1,
    Dead = 2
  };

  enum class StatusKind
  {
    Running = 0,
    Done = 1,
    Canceled = 2
  };

  struct calc_entry_t
  {
    std::string proc_name;
    CalcState state;
    double area;
    int64_t time_ms;
  };

  struct calc_request_t
  {
    std::string calc_name;
    std::vector< char > buffer;
  };

  struct process_t
  {
    pid_t pid;
    long long int seed;
    std::string current_calc;
    std::string set_name;
    std::deque< calc_request_t > queue;
    std::vector< char > read_buf;
    size_t threads;
    size_t tries;
    int pipe_fds_write_read[2];
    int pipe_fds_read_write[2];
    std::chrono::milliseconds time;
    double area;
    StatusKind kind;
    ProcState state = ProcState::Idle;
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
    std::mutex mtx;
    std::condition_variable cv;
    std::thread reader;
    std::atomic< bool > stop_reader = false;

    void reader_loop();
    void handle_reader(const std::string &proc_name);
    void handle_dead(const std::string &proc_name);
  };
}

#endif
