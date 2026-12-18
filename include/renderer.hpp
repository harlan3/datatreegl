#pragma once
#include "mindmap.hpp"
#include <string>
namespace mindmap {
class Renderer {
 public:
  Renderer(const Node& root, bool tapered_branches) : root_(root), tapered_branches_(tapered_branches) {}
  void run(int argc, char** argv, const std::string& window_title);
  const Node& root() const noexcept { return root_; }
  bool taperedBranches() const noexcept;
 private:
  const Node& root_;
  bool tapered_branches_;
};
} // namespace mindmap
