#include "string-utils.h"

#include <algorithm>
#include <cctype>

using namespace std;

namespace ccm::meld {

string StringUtils::toLower(const std::string &s) {
   string ret(s.size(), '\0');
   // Note that calling std::tolower(c) results in undefined behavior if c is an
   // int that is not representable as an unsigned char
   transform(s.begin(), s.end(), ret.begin(),
             [](unsigned char c) { return tolower(c); });

   return ret;
}

} // namespace ccm::meld