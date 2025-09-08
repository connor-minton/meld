#ifndef CCM_MELD_STRING_UTILS_H
#define CCM_MELD_STRING_UTILS_H

#include <string>

namespace ccm::meld {

class StringUtils {
public:
   static std::string toLower(const std::string &s);
   static bool startsWith(const std::string &s, const std::string &prefix);
};

} // namespace ccm::meld

#endif