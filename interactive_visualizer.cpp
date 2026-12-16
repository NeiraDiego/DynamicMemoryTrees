#include "dmt/parenthesis_to_bits.hpp"

#include <charconv>
#include <filesystem>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

namespace {

struct Node {
  std::size_t id{};
  std::size_t opening_position{};
  std::size_t closing_position{};
  std::vector<std::size_t> children;
};

class ExpandableTree {
 public:
  explicit ExpandableTree(const dmt::DynamicBitVector& bits) {
    if (bits.empty() || bits.range_min_max().excess != 0 || bits.range_min_max().minimum < 0) {
      throw std::invalid_argument("the bitvector is not a balanced-parentheses sequence");
    }

    nodes_.push_back(Node{0, 0, 0, {}});  // Virtual root, used only for forests.
    std::vector<std::size_t> open_nodes;
    for (std::size_t position = 0; position < bits.size(); ++position) {
      if (bits.at(position)) {
        const std::size_t id = nodes_.size();
        nodes_.push_back(Node{id, position, 0, {}});
        if (open_nodes.empty()) {
          top_level_nodes_.push_back(id);
        } else {
          nodes_[open_nodes.back()].children.push_back(id);
        }
        open_nodes.push_back(id);
      } else {
        const std::size_t id = open_nodes.back();
        nodes_[id].closing_position = position;
        open_nodes.pop_back();
      }
    }

    if (top_level_nodes_.size() == 1U) {
      root_id_ = top_level_nodes_.front();
    } else {
      nodes_[0].children = std::move(top_level_nodes_);
      root_id_ = 0;
    }
    expanded_.insert(root_id_);
  }

  [[nodiscard]] std::size_t node_count() const noexcept { return nodes_.size() - 1U; }

  void toggle_expansion(std::size_t id) {
    if (id >= nodes_.size()) {
      throw std::out_of_range("node does not exist");
    }
    if (id == 0U && root_id_ == 0U) {
      throw std::invalid_argument("the virtual root cannot be collapsed");
    }
    if (!nodes_[id].children.empty()) {
      if (expanded_.contains(id)) {
        expanded_.erase(id);
      } else {
        expanded_.insert(id);
      }
    }
    selected_node_ = id;
  }

  [[nodiscard]] std::size_t closing_position(std::size_t id) const {
    if (id == 0U || id >= nodes_.size()) {
      throw std::out_of_range("node does not exist");
    }
    return nodes_[id].closing_position;
  }

  void print() const {
    std::cout << "\x1B[2J\x1B[H";
    std::cout << "Nodes: " << node_count() << "\n";
    std::cout << "Use a node number to expand or collapse it. Type q to quit.\n";
    std::cout << "- expanded, + has hidden children, space is a leaf\n\n";
    if (selected_node_) {
      const Node& node = nodes_[*selected_node_];
      std::cout << "Node [" << node.id << "]: opens at bit " << node.opening_position
                << ", closes at bit " << closing_position(node.id) << "\n\n";
    }
    print_node(root_id_, "");
  }

 private:
  void print_node(std::size_t id, const std::string& indentation) const {
    const Node& node = nodes_[id];
    const bool expanded = expanded_.contains(id);
    const char marker = node.children.empty() ? ' ' : (expanded ? '-' : '+');
    if (id == 0U) {
      std::cout << indentation << marker << " [0] virtual root\n";
    } else {
      std::cout << indentation << marker << " [" << id << "]\n";
    }
    if (!expanded) {
      return;
    }
    for (const std::size_t child : node.children) {
      print_node(child, indentation + "  ");
    }
  }

  std::vector<Node> nodes_;
  std::vector<std::size_t> top_level_nodes_;
  std::unordered_set<std::size_t> expanded_;
  std::size_t root_id_{};
  std::optional<std::size_t> selected_node_;
};

[[nodiscard]] std::optional<std::size_t> parse_count(std::string_view value) {
  std::size_t result{};
  const auto [end, error] = std::from_chars(value.data(), value.data() + value.size(), result);
  if (error != std::errc{} || end != value.data() + value.size()) {
    throw std::invalid_argument("the parenthesis count must be a non-negative integer");
  }
  return result;
}

[[nodiscard]] std::filesystem::path resolve_input(std::string_view argument) {
  const std::filesystem::path direct(argument);
  if (std::filesystem::exists(direct)) {
    return direct;
  }
  const std::filesystem::path dataset = std::filesystem::path("data") / (std::string(argument) + ".par");
  if (std::filesystem::exists(dataset)) {
    return dataset;
  }
  throw std::runtime_error("file not found: " + std::string(argument));
}

}  // namespace

int main(int argc, char* argv[]) {
  try {
    if (argc < 2 || argc > 3) {
      std::cerr << "Usage: " << argv[0] << " <dataset-or-path> [parenthesis-count]\n";
      return 1;
    }

    const std::optional<std::size_t> count =
        argc == 3 ? parse_count(argv[2]) : std::optional<std::size_t>{};
    const std::filesystem::path input = resolve_input(argv[1]);
    const dmt::DynamicBitVector bits = dmt::parenthesis_to_bits(input, count);
    ExpandableTree tree(bits);

    tree.print();
    for (std::string command; std::cout << "\nExpand node: " && std::getline(std::cin, command);) {
      if (command == "q" || command == "quit") {
        break;
      }
      try {
        tree.toggle_expansion(*parse_count(command));
        tree.print();
      } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
      }
    }
  } catch (const std::exception& error) {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }
}
