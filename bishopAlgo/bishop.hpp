/**
 * This file contains all declarations and constants needed for the bishop
 * algorithm.
 */

#pragma once

#include <array>
#include <expected>
#include <memory>
#include <string>
#include <utility>

#include "types/types.hpp"

namespace bishop::board {

inline constexpr app::types::u32 StdWidth = 17;
inline constexpr app::types::u32 StdHeight = 9;
inline constexpr app::types::u32 EularPrime = 2147483647ull;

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
constexpr app::types::u32
twoDimensionsToOneIndex(const std::pair<app::types::u32, app::types::u32>,
                        const app::types::u32) noexcept;
constexpr void
updateBishopLoc(const bishop::board::Moves,
                std::pair<app::types::u32, app::types::u32> &,
                const std::pair<app::types::u32, app::types::u32>) noexcept;
void moveBishop(const app::types::u32 move,
                const std::unique_ptr<app::types::u32[]> &board,
                const std::pair<app::types::u32, app::types::u32>,
                std::pair<app::types::u32, app::types::u32> &) noexcept;
std::string
interpolateSymbols(const std::unique_ptr<app::types::u32[]> &,
                   const std::pair<app::types::u32, app::types::u32>) noexcept;
} // namespace bishop::detail

namespace bishop {
std::expected<std::string, bishop::errors::Type>
generateAscii(const std::size_t &,
              const app::types::u32 = bishop::board::StdWidth,
              const app::types::u32 = bishop::board::StdHeight) noexcept;
} // namespace bishop
