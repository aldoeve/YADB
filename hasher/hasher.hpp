/**
 * This file contains all declarations and constants needed for hashing to 256.
 */

#pragma once

#include "blake3.h"
#include <array>
#include <cstddef>
#include <cstdint>

namespace hasher {
std::array<std::uint8_t, BLAKE3_OUT_LEN> blake3_256(const void *,
                                                    size_t) noexcept;
} // namespace hasher