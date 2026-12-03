#include <array>
#include <blake3.h>
#include <cstdint>
#include <cstdlib>
#include <expected>
#include <iostream>
#include <ostream>
#include <string>

#include "bishopAlgo/bishop.hpp"
#include "hasher/hasher.hpp"
#include "errors/stream.hpp"

std::expected<void, app::errors::IoError> readFromCIN(std::string& userInput) noexcept {
  constexpr std::string_view prompt{"Enter Phrase: "};

  if (!(std::cout << prompt << std::flush)){
    return std::unexpected(app::errors::IoError::Cout);
  }
  if(!(std::getline(std::cin, userInput))){
    return std::unexpected(app::errors::IoError::Cin);
  }
  return {};
}

int main() {
  constexpr int CanNotReport{2};
  std::string userInput;

  if ( const auto r = readFromCIN(userInput); !r) {
    if (!(std::cerr << "Input Failed.")) return CanNotReport;
    return EXIT_FAILURE;
  }

  std::array<std::uint8_t, BLAKE3_OUT_LEN> hash {hasher::blake3_256(userInput.data(), userInput.size())};

  if (const auto r = bishop::generateAscii(hash)) {
    std::cout << *r << '\n';
  } else {
    std::cerr << "ERROR\n";
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}