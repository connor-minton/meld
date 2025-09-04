#include "database.h"

#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;
using namespace ccm::meld;
using json = nlohmann::json;

int main() {
   Database::Filters filters;
   filters.character = Database::Character::Terra;
   filters.inputCommands.push_back("Fire");
   for (const auto &prod : Database::filtered(filters)) {
      cout << prod.input1 << " + " << prod.input2 << " => "
           << prod.output;
      if (prod.abilityType) {
         cout << " [" << *prod.abilityType << ']';
      }
      cout << '\n';
   }
}