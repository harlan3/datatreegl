/*
 *  Data Tree GL
 *
 *  Copyright (C) 2027 Harlan Murphy
 *  Orbis Software - orbisoftware@gmail.com
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 */

#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace mindmap {
struct Vec3 {
	float x { }, y { }, z { };
};

struct Node {
	std::string id;
	std::string text;
	Node *parent { };                    // non-owning; children own descendants
	std::vector<std::unique_ptr<Node>> children;
	Vec3 position { };
	std::size_t leaf_count { 1 };
	std::size_t depth { };
	float branch_radius { 0.04f }; // radius at this node; used for tapered hemisphere edges
	Vec3 direction { 0.f, 0.f, 1.f }; // deterministic, upward-biased growth direction
	Vec3 trunk_base { };        // ground point for the visible hemisphere trunk
	bool has_trunk { false };
	std::vector<Vec3> branch_segments; // intermediate joints from parent to this node

	bool isLeaf() const noexcept {
		return children.empty();
	}
};

// Loads <map><node ...> recursively. TEXT and ID are read; missing values get safe defaults.
std::unique_ptr<Node> loadFreeMind(const std::string &path);
std::size_t countNodes(const Node &node) noexcept;
} // namespace mindmap
