#include <array>
#include <blake3.h>
#include <cstdint>
#include <cstdlib>
#include <expected>
#include <iostream>
#include <ostream>
#include <string>
#include <unistd.h>

#include "bishopAlgo/bishop.hpp"
#include "errors/stream.hpp"
#include "hasher/hasher.hpp"

std::expected<void, app::errors::IoError>
readFromCIN(std::string &userInput) noexcept {
  constexpr std::string_view prompt{"Enter Phrase: "};
  const bool inTerminal{static_cast<bool>(isatty(STDIN_FILENO))};

  if (inTerminal && !(std::cout << prompt << std::flush))
    return std::unexpected(app::errors::IoError::Cout);
  if (!(std::getline(std::cin, userInput)))
    return std::unexpected(app::errors::IoError::Cin);
  return {};
}

int main() {
  constexpr int CanNotReport{2};
  std::string userInput;

  if (const auto r{readFromCIN(userInput)}; !r) {
    if (!(std::cerr << "Input Failed."))
      return CanNotReport;
    return EXIT_FAILURE;
  }

  std::array<std::uint8_t, BLAKE3_OUT_LEN> hash{
      hasher::blake3_256(userInput.data(), userInput.size())};

  if (const auto r{bishop::generateAscii(hash)}) {
    if (!(std::cout << *r << std::endl))
      return CanNotReport;
  } else {
    if (!(std::cerr << "ERROR" << std::endl))
      return CanNotReport;
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}