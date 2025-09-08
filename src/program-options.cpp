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
      {}
   };

   _filters = Database::Filters{};

   int opt;
   while ((opt = getopt_long(argc, argv, ":i:o:a:", longopts, nullptr)) != -1) {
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
      throw Exception("Expected character (Terra, Ventus, or Aqua)");
   }
   if (numPositional > 1) {
      throw Exception("No more than one positional argument is allowed");
   }

   string character = StringUtils::toLower(argv[optind]);
   if (StringUtils::startsWith("terra", character)) {
      _filters.character = Database::Character::Terra;
   }
   else if (StringUtils::startsWith("ventus", character)) {
      _filters.character = Database::Character::Ventus;
   }
   else if (StringUtils::startsWith("aqua", character)) {
      _filters.character = Database::Character::Aqua;
   }
   else {
      throw Exception("Valid values for character are Terra, Ventus, and Aqua");
   }
}

}