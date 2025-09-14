#include "database.h"
#include "exceptions.h"
#include "program-options.h"
#include "string-utils.h"

#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;
using namespace ccm::meld;
using json = nlohmann::json;

int main(int argc, char **argv) try {
   ProgramOptions po;
   try {
      po.parse(argc, argv);
   }
   catch (const ccm::meld::Exception &ex) {
      cerr << "usage: meld [--input <command1> [--input <command2>]]\n"
              "            [--output <output-command>]\n"
              "            [--ability <ability>]\n"
              "            [--ability-type <ability-type>]\n"
              "            Terra|Ventus|Aqua|abilities\n";

      cerr << "error: " << ex.what() << '\n';
      return 1;
   }

   bool first = true;
   if (po.mode() == ProgramOptions::Mode::ShowAbilities) {
      for (const auto &[abilityType, crystals]
              : Database::data().at("AbilityTypes").items())
      {
         if (po.filters().abilityType
             && *po.filters().abilityType != abilityType[0])
         {
            continue;
         }

         optional<string> abilityFilter = po.filters().ability;
         if (abilityFilter) {
            abilityFilter = StringUtils::toLower(*abilityFilter);
         }

         vector<pair<string, string>> filtered;
         int width = 0;
         for (const auto &[crystal, ability] : crystals.items()) {
            if (abilityFilter
                && *abilityFilter != StringUtils::toLower(
                                        ability.get<string>()))
            {
               continue;
            }

            filtered.emplace_back(crystal, ability.get_ref<const string &>());

            if (crystal.size() > width) {
               width = crystal.size();
            }
         }

         if (!filtered.empty()) {
            if (first) {
               first = false;
            }
            else {
               cout << '\n';
            }
            cout << '[' << abilityType << "]\n";
            for (const auto &[crystal, ability] : filtered) {
               cout << setw(width) << left << crystal << " => "
                    << ability << '\n';
            }
         }
      }
   }
   else {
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
         if (prod.abilityType || prod.rare) {
            cout << " [";
            if (prod.abilityType) {
               cout << *prod.abilityType;
            }
            if (prod.rare) {
               cout << '*';
            }
            cout << ']';
         }
         cout << '\n';
      }
   }

   return 0;
}
catch (const json::exception &ex) {
   cerr << "error: Internal database error: " << ex.what() << '\n';
   return 1;
}