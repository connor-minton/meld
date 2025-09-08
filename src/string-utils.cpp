#include "string-utils.h"

#include <algorithm>
#include <cctype>

using namespace std;

namespace ccm::meld {

string StringUtils::toLower(const string &s) {
   string ret(s.size(), '\0');
   // Note that calling std::tolower(c) results in undefined behavior if c is an
   // int that is not representable as an unsigned char
   transform(s.begin(), s.end(), ret.begin(),
             [](unsigned char c) { return tolower(c); });

   return ret;
}

bool StringUtils::startsWith(const string &s, const string &prefix) {
   if (s.size() < prefix.size()) {
      return false;
   }

   for (size_t i = 0; i < prefix.size(); ++i) {
      if (s[i] != prefix[i]) {
         return false;
      }
   }

   return true;
}

} // namespace ccm::meld