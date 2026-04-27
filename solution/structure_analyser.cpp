#include <fstream>
#include <cmath>

#include "debug.h"
#include "utils.h"
#include "structure_analyser.h"
#include "atomic_database.h"



Vec3<double> StructureAnalyser::centre_of_mass () const
{
  Vec3<double> acc;
  double total_mass = 0.0;
  for (int i = 0; i < m_molecule.size(); ++i) {
    const double mass = m_db[m_molecule[i].symbol].mass;
    acc        += m_molecule[i].pos * mass;
    total_mass += mass;
  }
  if (total_mass <= 0.0)
    throw std::runtime_error ("unexpected error while computing centre of mass (total mass = 0)");
  return acc * (1.0 / total_mass);
}



double StructureAnalyser::radius_of_gyration () const
{
  const Vec3<double> com = centre_of_mass();
  double rg2 = 0.0, total_mass = 0.0;
  for (int i = 0; i < m_molecule.size(); ++i) {
    const double mass = m_db[m_molecule[i].symbol].mass;
    const Vec3<double> d = m_molecule[i].pos - com;
    rg2        += mass * d.dot(d);
    total_mass += mass;
  }
  if (total_mass <= 0.0)
    throw std::runtime_error ("unexpected error while computing centre of mass (total mass = 0)");
  return std::sqrt (rg2 / total_mass);
}



std::array<Vec3<double>,2> StructureAnalyser::bounding_box () const
{
  Vec3<double> mn = m_molecule[0].pos;
  Vec3<double> mx = m_molecule[0].pos;

  for (int i = 1; i < m_molecule.size(); ++i) {
    for (int k = 0; k < 3; ++k) {
      mn[k] = std::min (mn[k], m_molecule[i].pos[k]);
      mx[k] = std::max (mx[k], m_molecule[i].pos[k]);
    }
  }

  return { mn, mx };
}




std::vector<double> StructureAnalyser::pairwise_distances () const
{
  std::vector<double> out;

  for (int i = 0; i < m_molecule.size(); ++i)
    for (int j = i + 1; j < m_molecule.size(); ++j)
      out.push_back ((m_molecule[j].pos -  m_molecule[i].pos).norm());

  return out;
}




int StructureAnalyser::count_contacts (const std::vector<double>& pair_diff, double cutoff) const
{
  int k = 0;
  for (auto d : pair_diff)
    if (d <= cutoff)
      k++;

  return k;
}




void StructureAnalyser::write_report (const std::string& report_filename, double r_cutoff) const
{
  debug::log ("writing report to file \"" + report_filename + "\"...");

  const auto [pmin, pmax] = bounding_box();
  const std::vector<double> dists = pairwise_distances();

  std::ofstream outstream (report_filename);
  if (!outstream)
    throw std::runtime_error ("failed to open report file \"" + report_filename + "\"");

  outstream <<
    "Biomolecular Structure Analysis Report\n"
    "--------------------------------------\n"
    "Molecule file:      " << m_molecule.filename() << "\n"
    "Atom database:      " << m_db.filename() << "  (" << m_db.size() << " elements)\n"
    "Number of atoms:    " << m_molecule.size() << "\n\n"
    "Centre of mass:     " << centre_of_mass() << "\n"
    "Radius of gyration: " << radius_of_gyration() << "\n\n"
    "Bounding box (min): " << pmin << "\n"
    "Bounding box (max): " << pmax << "\n"
    "Box size:           " << pmax-pmin << "\n\n"
    "Pairwise distance statistics:\n"
    "  mean     = " << compute_mean (dists) << "\n"
    "  variance = " << compute_variance (dists)  << "\n"
    "  Contacts (pairs within " << r_cutoff << " A): " << count_contacts (dists, r_cutoff) << "\n";

  debug::log ("report written to file \"" + report_filename + "\" successfully");
}


