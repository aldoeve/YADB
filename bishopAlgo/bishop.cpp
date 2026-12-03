/**
 * The bishop algorithm that generates the ascii art.
 */

#include <cstddef>
#include <cstdint>
#include <expected>
#include <limits>
#include <memory>
#include <new>
#include <string>
#include <utility>

#include "bishop.hpp"

using u64 = std::uint64_t;

constexpr u64
bishop::detail::twoDimensionsToOneIndex(const std::pair<u64, u64> loc,
                                        const u64 width) noexcept {
  return loc.second * width + loc.first;
}

constexpr void bishop::detail::updateBishopLoc(
    const bishop::board::Moves move, std::pair<u64, u64> &loc,
    const std::pair<u64, u64> boardDimensions) noexcept {
  constexpr auto canDecrease = [](u64 a) { return a > 0; };
  constexpr auto canIncrease = [](u64 a, u64 highestVal) {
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
    return;
  case bishop::board::Moves::UpLeft:
    if (isUpValid(loc.second))
      --loc.second;
    if (isLeftValid(loc.first))
      --loc.first;
    return;
  case bishop::board::Moves::DownRight:
    if (isDownValid(loc.second, boardDimensions.second))
      ++loc.second;
    if (isRightValid(loc.first, boardDimensions.first))
      ++loc.first;
    return;
  case bishop::board::Moves::DownLeft:
    if (isDownValid(loc.second, boardDimensions.second))
      ++loc.second;
    if (isLeftValid(loc.first))
      --loc.first;
    return;
  }
  std::unreachable();
}

void bishop::detail::moveBishop(const u64 pair,
                                const std::unique_ptr<u64[]> &board,
                                std::pair<u64, u64> boardDimensions,
                                std::pair<u64, u64> &bishopLoc) noexcept {
  const bishop::board::Moves move{static_cast<bishop::board::Moves>(pair)};
  bishop::detail::updateBishopLoc(move, bishopLoc, boardDimensions);
  const u64 flattenedLoc{bishop::detail::twoDimensionsToOneIndex(
      bishopLoc, boardDimensions.first)};
  ++board[flattenedLoc];
}

std::string bishop::detail::interpolateSymbols(
    const std::unique_ptr<u64[]> &board,
    const std::pair<u64, u64> boardDimensions) noexcept {
  std::string canvas{""};
  const std::string topNBottom{
      bishop::board::kCorner +
      std::string(boardDimensions.first, bishop::board::kHorizontal) +
      bishop::board::kCorner};
  canvas += topNBottom;

  for (u64 i{0}; i < boardDimensions.first * boardDimensions.second; ++i) {
    if (i % boardDimensions.first == 0) {
      canvas += '\n';
      canvas += bishop::board::kVertical;
    }

    using bishop::board::symbols;
    canvas += symbols[board[i] % symbols.size()];

    if (i % boardDimensions.first == boardDimensions.first - 1) {
      canvas += bishop::board::kVertical;
    }
  }

  canvas += '\n';
  canvas += topNBottom;
  return canvas;
}

std::expected<std::string, bishop::errors::Type>
bishop::generateAscii(const std::size_t &hash, const u64 width,
                      const u64 height) noexcept {
  if (width == 0 || height == 0) {
    return std::unexpected(bishop::errors::Type::InvalidDimensions);
  }
  if (width > (std::numeric_limits<u64>::max() / height)) {
    return std::unexpected(bishop::errors::Type::Overflow);
  }

  const std::pair<u64, u64> boardDimensions{width, height};
  const u64 totalCells{boardDimensions.first * boardDimensions.second};
  std::pair<u64, u64> bishopLoc{width / 2, height / 2};

  std::unique_ptr<u64[]> board;

  try {
    board = std::make_unique<u64[]>(totalCells);
  } catch (const std::bad_alloc &) {
    return std::unexpected(bishop::errors::Type::OutOfMemory);
  } catch (...) {
    return std::unexpected(bishop::errors::Type::Cool);
  }

  constexpr const std::size_t totalBits{
      std::numeric_limits<std::size_t>::digits};

  const auto next = [](std::size_t a) { return a + 1; };
  const std::size_t shiftPair{2};
  const u64 keep2LeastSigBits{0b11u};
  const u64 addedMoves = (hash * bishop::board::EularPrime + 1) ^
                         ((hash * bishop::board::EularPrime + 1) >> 32);

  for (std::size_t i{0}; next(i) <= totalBits; i += shiftPair) {
    const u64 first{static_cast<u64>((hash >> i) & keep2LeastSigBits)};
    const u64 second{static_cast<u64>((addedMoves >> i) & keep2LeastSigBits)};
    bishop::detail::moveBishop(first, board, boardDimensions, bishopLoc);
    bishop::detail::moveBishop(second, board, boardDimensions, bishopLoc);
  }

  return bishop::detail::interpolateSymbols(board, boardDimensions);
}
