#ifndef CCM_TEST_TEST_EXPECT_H
#define CCM_TEST_TEST_EXPECT_H

#include <sstream>
#include <stdexcept>

#define TEST_EXPECT(expr) \
        testExpect((expr), #expr, __FILE__, __LINE__)

#define TEST_EXPECT_EQUAL(actual, expected) \
        testExpectEqual((actual), (expected), \
                        #actual, #expected, \
                        __FILE__, __LINE__)

#define TEST_FAIL(message) \
        testFail((message))

class FailedAssertion : public std::runtime_error {
public:
   using std::runtime_error::runtime_error;
};

inline void testExpect(bool value, const char *expr,
                       const char *file, int line)
{
   if (!value) {
      std::ostringstream oss;
      oss << file << ':' << line << ": "
          << "Expected `" << expr << '`';
      throw FailedAssertion(oss.str());
   }
}

template <typename TActual, typename TExpected>
void testExpectEqual(const TActual &actual, const TExpected &expected,
                     const char *aexpr, const char *eexpr,
                     const char *file, int line)
{
   if (actual != expected) {
      std::ostringstream oss;
      oss << file << ':' << line << ": "
          << "Expected `" << aexpr << "` to equal `" << eexpr
          << "`. Left: " << actual << ". Right: " << expected;
      throw FailedAssertion(oss.str());
   }
}

inline void testFail(const std::string &message) {
   throw FailedAssertion(message);
}

#endif