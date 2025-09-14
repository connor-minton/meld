#include "program-options.h"

#include "exceptions.h"
#include "string-utils.h"

#include <vector>

#include <getopt.h>

using namespace std;

namespace ccm::meld {

void ProgramOptions::parse(int argc, char **argv) {
   static const option longopts[] = {
      {"input", required_argument, nullptr, 'i'},
      {"output", required_argument, nullptr, 'o'},
      {"ability", required_argument, nullptr, 'a'},
      {"ability-type", required_argument, nullptr, 't'},
      {}
   };

   _filters = Database::Filters{};

   int opt;
   while ((opt = getopt_long(argc, argv, ":i:o:a:t:", longopts, nullptr)) != -1)
   {
      switch (opt) {
         case 'i':
            if (_filters.inputCommands.size() == 2) {
               throw Exception("No more than two inputs are allowed");
            }
            _filters.inputCommands.emplace_back(optarg);
            break;
         case 'o':
            if (_filters.outputCommand) {
               throw Exception("No more than one output is allowed");
            }
            _filters.outputCommand = optarg;
            break;
         case 'a':
            if (_filters.ability) {
               throw Exception("No more than one ability is allowed");
            }
            _filters.ability = optarg;
            break;
         case 't':
            if (_filters.abilityType) {
               throw Exception("No more than one ability type is allowed");
            }
            if (strlen(optarg) != 1) {
               throw Exception("Ability type is a single character");
            }
            _filters.abilityType = toupper((unsigned char)optarg[0]);
            break;
         case ':':
            throw Exception("Option '" + string(argv[optind])
                            + "' requires an argument");
         case '?':
            throw Exception("Unrecognized option: '" + string(1, optopt) + "'");
         default:
            throw Exception("Unexpected result for getopt_long(): "
                            + to_string(opt));
      }
   }

   int numPositional = argc - optind;

   if (numPositional <= 0) {
      throw Exception("Expected character (Terra, Ventus, or Aqua) "
                      "or mode (abilities)");
   }
   if (numPositional > 1) {
      throw Exception("No more than one positional argument is allowed");
   }

   string mode = StringUtils::toLower(argv[optind]);
   if (StringUtils::startsWith("abilities", mode)) {
      if (mode.size() < 2) {
         ostringstream oss;
         oss << "'" << mode << "' is ambiguous. "
             << "Did you mean 'Aqua' or 'abilities'?";
         throw Exception(oss.str());
      }
      _mode = Mode::ShowAbilities;
   }
   else {
      _mode = Mode::Filter;
      if (StringUtils::startsWith("terra", mode)) {
         _filters.character = Database::Character::Terra;
      }
      else if (StringUtils::startsWith("ventus", mode)) {
         _filters.character = Database::Character::Ventus;
      }
      else if (StringUtils::startsWith("aqua", mode)) {
         _filters.character = Database::Character::Aqua;
      }
      else {
         throw Exception("Valid values for character are Terra, Ventus, and "
                         "Aqua");
      }
   }
}

}