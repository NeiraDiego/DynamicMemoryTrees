#pragma once

#include "dmt/dynamic_bitvector.hpp"

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <optional>

namespace dmt {

// Loads '(' as 1 and ')' as 0. When max_parentheses is supplied, reading
// stops after that many parentheses and enough ')' bits are appended to close
// every still-open parenthesis. Whitespace is ignored; other characters and
// unmatched closing parentheses are rejected.
[[nodiscard]] DynamicBitVector parenthesis_to_bits(
    const std::filesystem::path& path,
    std::optional<std::size_t> max_parentheses = std::nullopt,
    std::uint16_t segment_bits = 64);

}  // namespace dmt
