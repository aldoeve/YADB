/**
 * This file contains all declarations and constants needed for the bishop
 * algorithm.
 */

#pragma once

#include <array>
#include <cstdint>
#include <expected>
#include <memory>
#include <string>
#include <utility>

namespace bishop::board {

inline constexpr std::uint64_t StdWidth = 17;
inline constexpr std::uint64_t StdHeight = 9;
inline constexpr std::uint64_t EularPrime = 2147483647ull;

inline constexpr std::array<char, 15> symbols{
    ' ', '.', 'o', '+', '=', '*', 'B', '0', 'X', '@', '%', '&', '#', '/', '^'};

inline constexpr char kCorner{'+'};
inline constexpr char kHorizontal{'-'};
inline constexpr char kVertical{'|'};

enum class Moves {
  UpLeft = 0b00,
  UpRight = 0b01,
  DownLeft = 0b10,
  DownRight = 0b11
};
} // namespace bishop::board

namespace bishop::errors {
enum class Type { Overflow, InvalidDimensions, OutOfMemory, Cool };
} // namespace bishop::errors

namespace bishop::detail {
constexpr std::uint64_t
twoDimensionsToOneIndex(const std::pair<std::uint64_t, std::uint64_t>,
                        const std::uint64_t) noexcept;
constexpr void
updateBishopLoc(const bishop::board::Moves,
                std::pair<std::uint64_t, std::uint64_t> &,
                const std::pair<std::uint64_t, std::uint64_t>) noexcept;
void moveBishop(const std::uint64_t move,
                const std::unique_ptr<std::uint64_t[]> &board,
                const std::pair<std::uint64_t, std::uint64_t>,
                std::pair<std::uint64_t, std::uint64_t> &) noexcept;
std::string
interpolateSymbols(const std::unique_ptr<std::uint64_t[]> &,
                   const std::pair<std::uint64_t, std::uint64_t>) noexcept;
} // namespace bishop::detail

namespace bishop {
std::expected<std::string, bishop::errors::Type>
generateAscii(const std::size_t &,
              const std::uint64_t = bishop::board::StdWidth,
              const std::uint64_t = bishop::board::StdHeight) noexcept;
} // namespace bishop
