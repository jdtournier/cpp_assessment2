#include <fstream>
#include <sstream>
#include <format>
#include <stdexcept>

#include "debug.h"
#include "atomic_database.h"

void AtomicDatabase::load (const std::string& db_filename)
{
  debug::log ("loading atom database from file \"" + db_filename + "\"...");

  m_filename = db_filename;

  std::ifstream instream (m_filename);
  if (!instream.is_open())
    throw std::runtime_error ("failed to open database file \"" + m_filename + "\"");

  std::string line;
  while (std::getline (instream, line)) {
    if (line.empty() || line[0] == '#')
      continue;
    std::istringstream linestream (line);
    Entry e;
    std::string name;
    int atomic_number;
    linestream >> atomic_number >> name >> e.symbol >> e.mass;
    if (!linestream)
      throw std::runtime_error ("error loading atom database from file \"" + m_filename + "\"\n"
          "   malformed line: \"" + line + "\"");

    m_entries.push_back(e);
  }

  debug::log (std::format ("loaded atom database with {} entries ", m_entries.size()));
}







const Entry& AtomicDatabase::operator[](const std::string& symbol) const
{
  for (const auto& e : m_entries)
    if (e.symbol == symbol)
      return e;

  throw std::out_of_range ("Unknown element symbol: " + symbol);
}
