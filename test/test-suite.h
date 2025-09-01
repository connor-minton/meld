#ifndef CCM_TEST_TEST_SUITE_H
#define CCM_TEST_TEST_SUITE_H

#include <functional>
#include <string>

class TestSuite {
public:
   virtual ~TestSuite() = default;
   virtual void run() = 0;

protected:
   TestSuite(const std::string &suiteName)
      : _name(suiteName)
      { }

   void run(const std::string &testDescription, std::function<void()> testFunc);
   int testNumber() const
      { return _testNumber; }
   const std::string &name() const
      { return _name; }

private:
   void success();
   void failure(const std::string &reason);

   int _testNumber = 1;
   std::string _name;
};

#endif