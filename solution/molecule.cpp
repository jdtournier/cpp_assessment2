#include <fstream>
#include <sstream>
#include <format>

#include "debug.h"
#include "molecule.h"



void Molecule::load (const std::string& molecule_filename)
{
  debug::log ("loading molecule description from file \"" + molecule_filename + "\"...");

  m_filename = molecule_filename;
  std::ifstream in (m_filename);
  if (!in)
    std::runtime_error ("failed to open molecule description file \"" + m_filename + "\"");

  m_atoms.clear();
  std::string line;
  while (std::getline(in, line)) {
    if (line.empty() || line[0] == '#')
      continue;

    std::istringstream linestream (line);
    std::string t;
    double x, y, z;
    if (!(linestream >> t >> x >> y >> z))
      throw std::runtime_error ("error loading molecule description from file \"" + m_filename + "\"\n"
          "  malformed line \"" + line + "\"");

    m_atoms.push_back ({ t, { x, y, z } });
  }

  debug::log (std::format ("molecule file \"{}\" loaded succesfully: found molecule of size {}",
        m_filename, m_atoms.size()));
}
