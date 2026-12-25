#include "area.hpp"

#include <random>
#include <thread>
#include <vector>
#include <numeric>

namespace
{
  using namespace abramov;
  using iterator = std::vector< size_t >::iterator;

  struct ThreadGuard
  {
    std::vector< std::thread > &v;
    ~ThreadGuard()
    {
      for (auto &t : v)
      {
        if (t.joinable())
        {
          t.join();
        }
      }
    }
  };

  void getInAllPoints(const ShapeSet &set, size_t per_th, long long int seed, iterator it_in, iterator it_all)
  {

    size_t in = 0;
    size_t all = 0;
    rectangle_t rect = set.frameSet();
    std::mt19937 gen(seed);
    std::uniform_real_distribution< double > randx(rect.x1, rect.x2);
    std::uniform_real_distribution< double > randy(rect.y1, rect.y2);
    for (size_t i = 0; i < per_th; ++i)
    {
      double x = randx(gen);
      double y = randy(gen);
      if (set.isPointIn(x, y))
      {
        ++in;
      }
      ++all;
    }
    *it_in = in;
    *it_all = all;
  }
}

double abramov::getSetArea(const ShapeSet &set, size_t threads, size_t tries, long long int seed)
{
  if (threads == 0)
  {
    throw std::logic_error("Threads must be positive");
  }
  if (set.cbegin() == set.cend())
  {
    throw std::logic_error("Empty set");
  }

  std::vector< std::thread > ths;
  ths.reserve(threads);
  ThreadGuard guard(ths);
  std::vector< size_t > ins(threads, 0);
  std::vector< size_t > alls(threads, 0);
  size_t per_th = tries / threads;
  size_t i = 0;
  for (; i < threads - 1; ++i)
  {
    ths.emplace_back(getInAllPoints, set, per_th, seed + i, ins.begin() + i, alls.begin() + i);
  }
  getInAllPoints(set, per_th, seed + i, ins.begin() + i, alls.begin() + i);
  for (auto &&th: ths)
  {
    th.join();
  }
  size_t in = std::accumulate(ins.begin(), ins.end(), static_cast< size_t >(0));
  size_t all = std::accumulate(alls.begin(), alls.end(), static_cast< size_t >(0));
  if (all == 0)
  {
    throw std::logic_error("No points");
  }
  rectangle_t rect = set.frameSet();
  double rect_area = (rect.x2 - rect.x1) * (rect.y2 - rect.y1);
  double area = rect_area * in / all;
  return area;
}
