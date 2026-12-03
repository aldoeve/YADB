/**
 * This file contains all declarations and constants needed for hashing to 256.
 */

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include "blake3.h"

namespace hasher {
    std::array<std::uint8_t, BLAKE3_OUT_LEN> blake3_256(const void*, size_t) noexcept;
}// namespace hasher