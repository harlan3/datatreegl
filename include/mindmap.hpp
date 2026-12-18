#pragma once
#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace mindmap {
struct Vec3 { float x{}, y{}, z{}; };

struct Node {
  std::string id;
  std::string text;
  Node* parent{};                       // non-owning; children own descendants
  std::vector<std::unique_ptr<Node>> children;
  Vec3 position{};
  std::size_t leaf_count{1};
  std::size_t depth{};
  float branch_radius{0.04f};            // radius at this node; used for tapered hemisphere edges
  Vec3 direction{0.f, 0.f, 1.f};          // deterministic, upward-biased growth direction
  Vec3 trunk_base{};                       // ground point for the visible hemisphere trunk
  bool has_trunk{false};
  std::vector<Vec3> branch_segments;       // intermediate joints from parent to this node

  bool isLeaf() const noexcept { return children.empty(); }
};

// Loads <map><node ...> recursively. TEXT and ID are read; missing values get safe defaults.
std::unique_ptr<Node> loadFreeMind(const std::string& path);
std::size_t countNodes(const Node& node) noexcept;
} // namespace mindmap
