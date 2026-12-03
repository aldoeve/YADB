#include <array>
#include <blake3.h>
#include <cstdint>

#include "hasher.hpp"

std::array<std::uint8_t, BLAKE3_OUT_LEN> hasher::blake3_256(const void * data, size_t len) noexcept {
    blake3_hasher hasher;
    blake3_hasher_init(&hasher);
    blake3_hasher_update(&hasher, data, len);
    std::array<std::uint8_t, BLAKE3_OUT_LEN> out;
    blake3_hasher_finalize(&hasher, out.data(), out.size());
    return out;
}