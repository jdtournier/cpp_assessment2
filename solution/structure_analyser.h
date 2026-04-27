#pragma once

#include <vector>
#include <string>
#include <array>

#include "vec3.h"
#include "molecule.h"
#include "atomic_database.h"

// A class to hold all the information and methods required for the analysis:
class StructureAnalyser {
  public:
    StructureAnalyser (const AtomicDatabase& db, const Molecule& m) :
      m_db (db), m_molecule(m) { }

    Vec3<double> centre_of_mass () const;
    double radius_of_gyration () const;
    std::array<Vec3<double>,2> bounding_box () const;
    std::vector<double> pairwise_distances () const;
    int count_contacts (const std::vector<double>& pair_diff, double cutoff) const;

    void write_report (const std::string& report_filename, double r_cutoff) const;

  private:
    const AtomicDatabase& m_db;
    const Molecule& m_molecule;
};
