#ifndef CCM_MELD_PROGRAM_OPTIONS_H
#define CCM_MELD_PROGRAM_OPTIONS_H

#include "database.h"

namespace ccm::meld {

class ProgramOptions {
public:
   enum class Mode { Filter, ShowAbilities };

   void parse(int argc, char **argv);

   Mode mode() const
      { return _mode; }

   const Database::Filters &filters() const
      { return _filters; }

private:
   Mode _mode{};
   Database::Filters _filters{};
};

}

#endif