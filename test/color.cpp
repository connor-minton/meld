#include "color.h"

#include <iostream>

#include <unistd.h>

using namespace std;

ostream &operator<<(ostream &out, Color color) {
   // If the user has done something unorthodox with cout and cin, then that's
   // their problem...
   if (&out == &cout && isatty(STDOUT_FILENO)
       || &out == &cerr && isatty(STDERR_FILENO))
   {
      switch (color) {
      case Color::Clear:
         out << "\033[0m";
         break;
      case Color::Red:
         out << "\033[31m";
         break;
      case Color::Green:
         out << "\033[32m";
         break;
      case Color::Yellow:
         out << "\033[33m";
         break;
      }
   }
   return out;
}