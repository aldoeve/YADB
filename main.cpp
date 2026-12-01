#include <cstddef>
#include <functional>
#include <iostream>
#include <string>

#include "bishopAlgo/bishop.hpp"

int main() {
  std::string test = "pokemon";
  std::size_t h = std::hash<std::string>{}(test);

  if (const auto r = bishop::generateAscii(h, 5, 4)) {
    std::cout << *r << '\n';
  } else {
    std::cerr << "ERROR\n";
    return EXIT_FAILURE;
  }
}