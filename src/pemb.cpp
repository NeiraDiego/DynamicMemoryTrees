#include "dmt/pemb.hpp"

#include <stdexcept>
#include <string>
#include <utility>

namespace dmt {
namespace {

[[nodiscard]] DynamicBitVector make_bitvector(const std::vector<bool>& bits, std::uint16_t segment_bits) {
  DynamicBitVector result(segment_bits);
  for (const bool bit : bits) {
    result.insert(result.size(), bit);
  }
  return result;
}

}  // namespace

DynamicPemb::DynamicPemb(DynamicBitVector spanning_tree, DynamicBitVector dual_tree,
                         DynamicBitVector incidence_sequence)
    : spanning_tree_(std::move(spanning_tree)), dual_tree_(std::move(dual_tree)),
      incidence_sequence_(std::move(incidence_sequence)) {
  validate_tree(spanning_tree_, "spanning tree");
  validate_tree(dual_tree_, "dual tree");
  const std::size_t primal_bits = incidence_sequence_.rank1(incidence_sequence_.size());
  if (primal_bits != spanning_tree_.size() ||
      incidence_sequence_.size() - primal_bits != dual_tree_.size()) {
    throw std::invalid_argument("incidence sequence must contain one entry per tree bit");
  }

  vertices_ = spanning_tree_.rank1(spanning_tree_.size());
  faces_ = dual_tree_.rank1(dual_tree_.size());
  edges_ = vertices_ + faces_ - 2U;
}

DynamicPemb DynamicPemb::from_parentheses(const std::vector<bool>& spanning_tree,
                                           const std::vector<bool>& dual_tree,
                                           const std::vector<bool>& incidence_sequence,
                                           std::uint16_t segment_bits) {
  return DynamicPemb(make_bitvector(spanning_tree, segment_bits), make_bitvector(dual_tree, segment_bits),
                     make_bitvector(incidence_sequence, segment_bits));
}

std::size_t DynamicPemb::vertex_count() const noexcept { return vertices_; }
std::size_t DynamicPemb::edge_count() const noexcept { return edges_; }
std::size_t DynamicPemb::face_count() const noexcept { return faces_; }
const DynamicBitVector& DynamicPemb::incidence_sequence() const noexcept { return incidence_sequence_; }
const DynamicBitVector& DynamicPemb::spanning_tree() const noexcept { return spanning_tree_; }
const DynamicBitVector& DynamicPemb::dual_tree() const noexcept { return dual_tree_; }

bool DynamicPemb::bit_at(std::size_t position) const {
  if (position >= incidence_sequence_.size()) {
    throw std::out_of_range("incidence position out of range");
  }
  const std::size_t primal_before = incidence_sequence_.rank1(position);
  return incidence_sequence_.at(position) ? spanning_tree_.at(primal_before)
                                          : dual_tree_.at(position - primal_before);
}

std::size_t DynamicPemb::vertex_opening(std::size_t vertex_id) const {
  return opening_position(spanning_tree_, vertex_id, "vertex");
}

std::size_t DynamicPemb::vertex_closing(std::size_t vertex_id) const {
  const std::size_t opening = vertex_opening(vertex_id);
  return *spanning_tree_.find_close(opening);
}

std::size_t DynamicPemb::face_opening(std::size_t face_id) const {
  return opening_position(dual_tree_, face_id, "face");
}

std::size_t DynamicPemb::face_closing(std::size_t face_id) const {
  const std::size_t opening = face_opening(face_id);
  return *dual_tree_.find_close(opening);
}

void DynamicPemb::validate_tree(const DynamicBitVector& tree, const char* name) {
  const RangeMinMaxSummary summary = tree.range_min_max();
  if (tree.size() < 2U || !tree.at(0) || tree.at(tree.size() - 1U) || summary.excess != 0 ||
      summary.minimum < 0 || tree.find_close(0) != tree.size() - 1U) {
    throw std::invalid_argument(std::string(name) + " must be one balanced-parentheses tree");
  }
}

std::size_t DynamicPemb::opening_position(const DynamicBitVector& tree, std::size_t id, const char* name) {
  if (const auto position = tree.select1(id)) {
    return *position;
  }
  throw std::out_of_range(std::string(name) + " ID out of range");
}

}  // namespace dmt
