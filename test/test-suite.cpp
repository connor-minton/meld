#include "test-suite.h"

#include "color.h"

#include <iomanip>
#include <iostream>

using namespace std;

void TestSuite::run(const string &testDescription, function<void()> testFunc) {
   cout << Color::Yellow
        << "[" << _name << " TEST " << _testNumber << " BEGIN: "
        << testDescription << "]\n"
        << Color::Clear;
   try {
      testFunc();
      success();
   }
   catch (bad_alloc &) {
      // This is very bad...
      throw;
   }
   catch (const exception &ex) {
      failure(ex.what());
   }
   catch (...) {
      failure("Unknown exception");
   }

   ++_testNumber;
}

void TestSuite::success() {
   cout << Color::Green
        << "[" << _name << " TEST " << _testNumber << " PASS]\n"
        << Color::Clear;
}

void TestSuite::failure(const string &reason) {
   cout << Color::Red
        << "[" << _name << " TEST " << _testNumber << " FAIL: "
        << reason << "]\n"
        << Color::Clear;
}