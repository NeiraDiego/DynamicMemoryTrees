#include "dmt/parenthesis_to_bits.hpp"

#include <cctype>
#include <fstream>
#include <stdexcept>

namespace dmt {

DynamicBitVector parenthesis_to_bits(const std::filesystem::path& path,
                                    std::optional<std::size_t> max_parentheses,
                                    std::uint16_t segment_bits) {
  std::ifstream input(path);
  if (!input) {
    throw std::runtime_error("could not open parentheses file: " + path.string());
  }

  DynamicBitVector result(segment_bits);
  std::size_t read_parentheses{};
  std::size_t open_parentheses{};
  for (char character; input.get(character);) {
    if (character != '(' && character != ')') {
      if (std::isspace(static_cast<unsigned char>(character)) != 0) {
        continue;
      }
      throw std::runtime_error("invalid character in parentheses file: " + path.string());
    }
    if (max_parentheses && read_parentheses == *max_parentheses) {
      break;
    }

    if (character == '(') {
      result.insert(result.size(), true);
      ++open_parentheses;
    } else {
      if (open_parentheses == 0U) {
        throw std::runtime_error("unmatched closing parenthesis in: " + path.string());
      }
      result.insert(result.size(), false);
      --open_parentheses;
    }
    ++read_parentheses;
  }

  while (open_parentheses != 0U) {
    result.insert(result.size(), false);
    --open_parentheses;
  }
  return result;
}

}  // namespace dmt
