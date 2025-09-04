#include "database.h"

#include "string-utils.h"

using namespace std;
using json = nlohmann::json;

namespace ccm::meld {

optional<json> Database::_data;

const json & Database::data() {
   if (!_data) {
      _data = json::parse(meldData, meldData + meldData_len);
   }
   return *_data;
}

vector<Database::Production>
Database::filtered(const Filters &filters) {
   vector<Production> productions;

   Filters lowerFilters = filters;
   for (auto &s : lowerFilters.inputCommands) {
      s = StringUtils::toLower(s);
   }
   if (lowerFilters.outputCommand) {
      lowerFilters.outputCommand =
         StringUtils::toLower(*lowerFilters.outputCommand);
   }
   if (lowerFilters.ability) {
      lowerFilters.ability =
         StringUtils::toLower(*lowerFilters.ability);
   }

   for (const auto &[commandName, command] : data().at("Commands").items()) {
      if ((filters.character == Character::Terra
              && !command.at("Terra").get<bool>())
          ||
          (filters.character == Character::Aqua
              && !command.at("Aqua").get<bool>())
          ||
          (filters.character == Character::Ventus
              && !command.at("Ventus").get<bool>()))
      {
         continue;
      }

      string output = StringUtils::toLower(commandName);
      if (lowerFilters.outputCommand && *lowerFilters.outputCommand != output) {
         continue;
      }

      for (const auto &recipe : command.at("Recipes")) {
         if ((filters.character == Character::Terra
                 && !recipe.at("Terra").get<bool>())
             ||
             (filters.character == Character::Aqua
                 && !recipe.at("Aqua").get<bool>())
             ||
             (filters.character == Character::Ventus
                 && !recipe.at("Ventus").get<bool>()))
         {
            continue;
         }

         string input1 = StringUtils::toLower(recipe.at("Slot1"));
         string input2 = StringUtils::toLower(recipe.at("Slot2"));

         bool skip = false;
         for (const auto &input : lowerFilters.inputCommands) {
            if (input != input1 && input != input2) {
               skip = true;
               break;
            }
         }
         if (skip) {
            continue;
         }

         auto &production = productions.emplace_back();
         production.input1 = recipe.at("Slot1");
         production.input2 = recipe.at("Slot2");
         production.output = commandName;

         auto abilityTypeIt = recipe.find("AbilityType");
         if (abilityTypeIt != recipe.end() && abilityTypeIt->is_string()) {
            auto &abilityType = abilityTypeIt->get_ref<const string&>();
            if (!abilityType.empty()) {
               production.abilityType = abilityType[0];
            }
         }
      }
   }

   return productions;
}

} // namespace ccm::meld