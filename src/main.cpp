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

   for (const auto &prod : Database::filtered(po.filters())) {
      cout << prod.input1 << " + " << prod.input2 << " => "
           << prod.output;
      if (prod.abilityType) {
         cout << " [" << *prod.abilityType << ']';
      }
      cout << '\n';
   }
}