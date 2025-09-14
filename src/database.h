#ifndef CCM_MELD_DATABASE_H
#define CCM_MELD_DATABASE_H

#include "data.h"

#include <nlohmann/json.hpp>

#include <optional>
#include <set>

namespace ccm::meld {

class Database {
public:
   enum class Character { Terra, Ventus, Aqua };

   struct Filters {
      Character character;
      std::optional<std::string> outputCommand;
      std::vector<std::string> inputCommands;
      std::optional<std::string> ability;
      std::optional<char> abilityType;
   };

   struct Production {
      std::string input1;
      std::string input2;
      std::string output;
      std::optional<char> abilityType;
      bool rare;
   };

   static const nlohmann::json &data();
   static std::vector<Production> filtered(const Filters &filters);

private:
   static std::optional<nlohmann::json> _data;
   static std::map<std::string, std::set<char>> _abilities;
};

} // namespace ccm::meld

#endif