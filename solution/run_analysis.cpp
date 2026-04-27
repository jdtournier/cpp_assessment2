#include <iostream>
#include <string>

#include "debug.h"
#include "vec3.h"
#include "atomic_database.h"
#include "atom.h"
#include "molecule.h"
#include "structure_analyser.h"


int main (int argc, char* argv[])
{
  debug::set_verbose_mode (argc, argv);

  if (argc < 4 || argc > 5) {
    std::cerr <<
      "ERROR: invalid number of arguments.\n\n"
      "Command usage:\n\n"
      "   " << argv[0] << " atom_database molecule_description report_file [r_cutoff]\n";
    return 1;
  }


  try {
    // main processing block:

    AtomicDatabase db (argv[1]);
    Molecule molecule (argv[2]);
    StructureAnalyser analyser (db, molecule);

    const double r_cutoff = argc>4 ? std::stod (argv[4]) : 5.0;

    analyser.write_report (argv[3], r_cutoff);

    // end of main processing block
  }
  catch (std::exception& err) {
    // if any exceptions were thrown, we can handle them here:
    std::cerr << "ERROR: " << err.what() << " - aborting\n";
    return 1;
  }
  catch (...) { // <- the catch-all handler
    std::cerr << "ERROR: exception of unknown type was thrown - aborting\n";
    return 1;
  }

  return 0;
}

