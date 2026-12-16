#pragma once

#include "dmt/dynamic_bitvector.hpp"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace dmt {

// Minimal interface for a planar embedding represented by a primal spanning
// tree and its dual spanning tree. The trees use 1 for '(' and 0 for ')'.
class IPemb {
 public:
  virtual ~IPemb() = default;

  [[nodiscard]] virtual std::size_t vertex_count() const noexcept = 0;
  [[nodiscard]] virtual std::size_t edge_count() const noexcept = 0;
  [[nodiscard]] virtual std::size_t face_count() const noexcept = 0;

  [[nodiscard]] virtual const DynamicBitVector& spanning_tree() const noexcept = 0;
  [[nodiscard]] virtual const DynamicBitVector& dual_tree() const noexcept = 0;

  // IDs follow opening-parenthesis order and are zero based.
  [[nodiscard]] virtual std::size_t vertex_opening(std::size_t vertex_id) const = 0;
  [[nodiscard]] virtual std::size_t vertex_closing(std::size_t vertex_id) const = 0;
  [[nodiscard]] virtual std::size_t face_opening(std::size_t face_id) const = 0;
  [[nodiscard]] virtual std::size_t face_closing(std::size_t face_id) const = 0;
};

// First CPU implementation of IPemb. It owns the two balanced-parentheses
// trees. The incidence sequence A from the full PEMB representation is
// intentionally not present yet, so edge navigation is not exposed.
class DynamicPemb final : public IPemb {
 public:
  DynamicPemb(DynamicBitVector spanning_tree, DynamicBitVector dual_tree);

  [[nodiscard]] static DynamicPemb from_parentheses(const std::vector<bool>& spanning_tree,
                                                     const std::vector<bool>& dual_tree,
                                                     std::uint16_t segment_bits = 64);

  [[nodiscard]] std::size_t vertex_count() const noexcept override;
  [[nodiscard]] std::size_t edge_count() const noexcept override;
  [[nodiscard]] std::size_t face_count() const noexcept override;
  [[nodiscard]] const DynamicBitVector& spanning_tree() const noexcept override;
  [[nodiscard]] const DynamicBitVector& dual_tree() const noexcept override;
  [[nodiscard]] std::size_t vertex_opening(std::size_t vertex_id) const override;
  [[nodiscard]] std::size_t vertex_closing(std::size_t vertex_id) const override;
  [[nodiscard]] std::size_t face_opening(std::size_t face_id) const override;
  [[nodiscard]] std::size_t face_closing(std::size_t face_id) const override;

 private:
  static void validate_tree(const DynamicBitVector& tree, const char* name);
  static std::size_t opening_position(const DynamicBitVector& tree, std::size_t id, const char* name);

  DynamicBitVector spanning_tree_;
  DynamicBitVector dual_tree_;
  std::size_t vertices_{};
  std::size_t edges_{};
  std::size_t faces_{};
};

}  // namespace dmt
