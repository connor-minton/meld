#ifndef CCM_TEST_COLOR_H
#define CCM_TEST_COLOR_H

#include <ostream>

enum class Color {
   Clear,
   Red,
   Green,
   Yellow
};

std::ostream &operator<<(std::ostream &out, Color color);

#endif