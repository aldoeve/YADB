/**
 * The bishop algorithm that generates the ascii art.
 */

#include <cstddef>
#include <expected>
#include <limits>
#include <memory>
#include <string>
#include <utility>

#include "bishop.hpp"
#include "types/types.hpp"

constexpr app::types::u32 bishop::detail::twoDimensionsToOneIndex(
    const std::pair<app::types::u32, app::types::u32> loc,
    const app::types::u32 width) noexcept {
  return loc.second * width + loc.first;
}

constexpr void bishop::detail::updateBishopLoc(
    const bishop::board::Moves move,
    std::pair<app::types::u32, app::types::u32> &loc,
    const std::pair<app::types::u32, app::types::u32>
        boardDimensions) noexcept {
  constexpr auto canDecrease = [](app::types::u32 a) { return a > 0; };
  constexpr auto canIncrease = [](app::types::u32 a,
                                  app::types::u32 highestVal) {
    return a < highestVal - 1;
  };
  constexpr auto isUpValid = canDecrease;
  constexpr auto isLeftValid = canDecrease;
  constexpr auto isRightValid = canIncrease;
  constexpr auto isDownValid = canIncrease;

  switch (move) {
  case bishop::board::Moves::UpRight:
    if (isUpValid(loc.second))
      --loc.second;
    if (isRightValid(loc.first, boardDimensions.first))
      ++loc.first;
    break;
  case bishop::board::Moves::UpLeft:
    if (isUpValid(loc.second))
      --loc.second;
    if (isLeftValid(loc.first))
      --loc.first;
    break;
  case bishop::board::Moves::DownRight:
    if (isDownValid(loc.second, boardDimensions.second))
      ++loc.second;
    if (isRightValid(loc.first, boardDimensions.first))
      ++loc.first;
    break;
  case bishop::board::Moves::DownLeft:
    if (isDownValid(loc.second, boardDimensions.second))
      ++loc.second;
    if (isLeftValid(loc.first))
      --loc.first;
    break;
  }
  std::unreachable();
}

void moveBishop(
    const app::types::u32 pair, const std::unique_ptr<app::types::u32[]> &board,
    std::pair<app::types::u32, app::types::u32> boardDimensions,
    std::pair<app::types::u32, app::types::u32> &bishopLoc) noexcept {
  const bishop::board::Moves move{static_cast<bishop::board::Moves>(pair)};
  bishop::detail::updateBishopLoc(move, bishopLoc, boardDimensions);
}

std::string bishop::detail::interpolateSymbols(
    const std::unique_ptr<app::types::u32[]> &board) noexcept {
  return "";
}

std::expected<std::string, bishop::errors::Type>
bishop::generateAscii(const std::size_t &hash, const app::types::u32 width,
                      const app::types::u32 height) noexcept {
  if (width == 0 || height == 0) {
    return std::unexpected(bishop::errors::Type::InvalidDimensions);
  }
  if (width > (std::numeric_limits<app::types::u32>::max() / height)) {
    return std::unexpected(bishop::errors::Type::Overflow);
  }

  const std::pair<app::types::u32, app::types::u32> boardDimensions{width,
                                                                    height};
  const app::types::u32 totalCells{boardDimensions.first *
                                   boardDimensions.second};
  const auto board{std::make_unique<app::types::u32[]>(totalCells)};
  std::pair<app::types::u32, app::types::u32> bishopLoc{width / 2, height / 2};

  constexpr const std::size_t totalBits{
      std::numeric_limits<std::size_t>::digits};

  const auto next = [](std::size_t a) { return a + 1; };
  const std::size_t shiftPair{2};
  const app::types::u32 keep2LeastSigBits{0b11u};

  for (std::size_t i{0}; next(i) <= totalBits; i += shiftPair) {
    const app::types::u32 pair{
        static_cast<app::types::u32>((hash >> i) & keep2LeastSigBits)};
    bishop::detail::moveBishop(pair, board, boardDimensions, bishopLoc);
  }

  return bishop::detail::interpolateSymbols(board);
}
