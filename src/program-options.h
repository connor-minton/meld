#ifndef CCM_MELD_PROGRAM_OPTIONS_H
#define CCM_MELD_PROGRAM_OPTIONS_H

#include "database.h"

namespace ccm::meld {

class ProgramOptions {
public:
   void parse(int argc, char **argv);

   const Database::Filters &filters() const
      { return _filters; }

private:
   Database::Filters _filters{};
};

}

#endif