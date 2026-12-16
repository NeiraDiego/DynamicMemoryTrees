#pragma once

#include "dmt/dynamic_bitvector.hpp"

#include <string>

namespace dmt {

// Renders a balanced-parentheses bitvector. Bit 1 opens a node and bit 0
// closes it. A sequence with multiple top-level trees is rendered beneath a
// virtual root numbered 0. Throws std::invalid_argument if unbalanced.
[[nodiscard]] std::string visualize_small_tree(const DynamicBitVector& bits);

}  // namespace dmt
