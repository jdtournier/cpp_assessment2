#pragma once

#include <string>
#include <vector>

// A simple placeholder to hold a entry in the atomic database:
struct Entry {
  std::string symbol;
  double mass;
};

// A class to hold the database of atomic information:
class AtomicDatabase {
  public:
    AtomicDatabase() = default;
    AtomicDatabase (const std::string& db_filename) { load (db_filename); }

    // load the database from the file specified:
    void load (const std::string& db_filename);
    // query the filename that the database was originally loaded from:
    const std::string& filename () const { return m_filename; }

    // the number of entries in the databae:
    int size () const { return m_entries.size(); }

    // a method to look up an entry from the database given the atomic symbol:
    const Entry& operator[] (const std::string& symbol) const;

  private:
    std::string m_filename;
    std::vector<Entry> m_entries;
};
