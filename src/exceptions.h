#ifndef CCM_MELD_EXCEPTIONS_H
#define CCM_MELD_EXCEPTIONS_H

#include <stdexcept>

namespace ccm::meld {

class Exception : public std::exception {
public:
   explicit Exception(const std::string &error)
      : ex{error}
      { }

   explicit Exception(const char *error)
      : ex{error}
      { }

   Exception(const Exception &) noexcept = default;

   Exception &operator=(const Exception &) noexcept = default;

   virtual ~Exception() = default;

   const char *what() const noexcept override
      { return ex.what(); }

private:
   // We really are just using this as storage for the error message. That's
   // important because std::runtime_error uses a reference counted string that
   // promises not to throw exceptions during copy operations.
   std::runtime_error ex;
};

}

#endif