#pragma once

#include <string>
#include <vector>

#include "atom.h"

// an object to hold the relevant information about a molecule, along with
// method to load and manipulate the informoation:
class Molecule {
  public:
    Molecule() = default;
    Molecule (const std::string& molecule_filename) {
      load (molecule_filename);
    }

    void load(const std::string& molecule_filename);
    const std::string& filename () const { return m_filename; }

    int size() const { return m_atoms.size(); }

    const Atom& operator[](int i) const { return m_atoms.at(i); }

  private:
    std::string m_filename;
    std::vector<Atom> m_atoms;
};
