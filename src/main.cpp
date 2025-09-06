#include "database.h"
#include "exceptions.h"
#include "program-options.h"

#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;
using namespace ccm::meld;
using json = nlohmann::json;

int main(int argc, char **argv) {
   ProgramOptions po;
   try {
      po.parse(argc, argv);
   }
   catch (const ccm::meld::Exception &ex) {
      cerr << "usage: meld [--input <command1> [--input <command2>]]\n"
              "            [--output <output-command>]\n"
              "            [--ability <ability>]\n"
              "            <character (Terra|Ventus|Aqua)>\n";

      cerr << "error: " << ex.what() << '\n';
      return 1;
   }

   size_t col1 = 0;
   size_t col2 = 0;
   size_t col3 = 0;

   auto matchingProductions = Database::filtered(po.filters());

   for (const auto &prod : matchingProductions) {
      if (prod.input1.size() > col1) {
         col1 = prod.input1.size();
      }
      if (prod.input2.size() > col2) {
         col2 = prod.input2.size();
      }
      if (prod.output.size() > col3) {
         col3 = prod.output.size();
      }
   }

   for (const auto &prod : matchingProductions) {
      cout << setw(col1) << left << prod.input1 << " + "
           << setw(col2) << left << prod.input2 << " => "
           << setw(col3) << left << prod.output;
      if (prod.abilityType) {
         cout << " [" << *prod.abilityType << ']';
      }
      cout << '\n';
   }
}