#pragma once
#include "mindmap.hpp"
namespace mindmap {
// The viewer intentionally provides one organic, upward-growing hemisphere layout.
struct LayoutOptions { static constexpr float radius = 20.f; };
void layout(Node& root, const LayoutOptions& options);
} // namespace mindmap
