#include "data.h"

#include <nlohmann/json.hpp>

#include <iostream>
#include <sstream>

using namespace std;
using namespace ccm::meld;
using json = nlohmann::json;

int main() {
   string dataStr(meldData, meldData + meldData_len);
   auto data = json::parse(istringstream(dataStr));
   cout << data["Commands"]["Fira"] << '\n';
}