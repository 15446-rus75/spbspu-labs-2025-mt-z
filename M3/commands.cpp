#include "commands.hpp"
#include "ioutils.hpp"

void abramov::getCommands(CommandTable &table, ShapeCollection &shapes, SetCollection &sets, std::istream &in, std::ostream &out, ProcessManager &man)
{
  table["circle"] = std::bind(circle, std::ref(shapes), std::ref(in));
  table["set"] = std::bind(set, std::ref(shapes), std::ref(sets), std::ref(in));
  table["show"] = std::bind(show, std::ref(shapes), std::ref(in), std::ref(out));
  table["showset"] = std::bind(showset, std::ref(sets), std::ref(in), std::ref(out));
  table["frame"] = std::bind(frame, std::ref(shapes), std::ref(in), std::ref(out));
  table["frameset"] = std::bind(frameset, std::ref(sets), std::ref(in), std::ref(out));
  table["ellipse"] = std::bind(ellipse, std::ref(shapes), std::ref(in));
  table["rotate"] = std::bind(rotate, std::ref(shapes), std::ref(in));
  table["spawn"] = std::bind(spawn, std::ref(man), std::ref(in));
  table["area-on"] = std::bind(area_on, std::ref(man), std::ref(in));
  table["status"] = std::bind(status, std::ref(man), std::ref(in), std::ref(out));
  table["wait"] = std::bind(wait, std::ref(man), std::ref(in), std::ref(out));
  table["timeout"] = std::bind(timeout, std::ref(man), std::ref(in), std::ref(out));
  table["kill"] = std::bind(kill, std::ref(man), std::ref(in));
}
