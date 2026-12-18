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

#include "layout.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>

namespace mindmap {
namespace {
constexpr float kPi = 3.14159265358979323846f;
float clampFloat(float v, float lo, float hi) {
	return std::max(lo, std::min(v, hi));
}
Vec3 add(const Vec3 &a, const Vec3 &b) {
	return {a.x+b.x, a.y+b.y, a.z+b.z};
}
Vec3 scale(const Vec3 &v, float s) {
	return {v.x*s, v.y*s, v.z*s};
}
Vec3 normalize(const Vec3 &v) {
	const float n = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
	return n > .0001f ? scale(v, 1.f / n) : Vec3 { 0.f, 0.f, 1.f };
}

std::size_t measure(Node &n, std::size_t depth) {
	n.depth = depth;
	n.has_trunk = false;
	n.branch_segments.clear();
	if (n.isLeaf())
		return n.leaf_count = 1;
	n.leaf_count = 0;
	for (auto &c : n.children)
		n.leaf_count += measure(*c, depth + 1);
	return n.leaf_count;
}
float branchRadius(const Node &n, std::size_t leaves) {
	const float share = static_cast<float>(n.leaf_count)
			/ static_cast<float>(std::max<std::size_t>(1, leaves));
	return .075f + .38f * std::sqrt(share);
}
std::uint32_t stableHash(const std::string &s) {
	std::uint32_t h = 2166136261u;
	for (std::string::const_iterator i = s.begin(); i != s.end(); ++i) {
		h ^= static_cast<unsigned char>(*i);
		h *= 16777619u;
	}
	return h;
}
float randomUnit(const Node &n, std::uint32_t salt) {
	return static_cast<float>(stableHash(n.id) ^ (salt * 0x9e3779b9u))
			/ 4294967295.f;
}
Vec3 randomUpwardDirection(const Node &n, float azimuth,
		std::uint32_t segment) {
	const float a = azimuth + (randomUnit(n, 11u + segment) - .5f) * 2.7f;
	const float up = .0f + randomUnit(n, 41u + segment) * .75f;
	const float horizontal = std::sqrt(std::max(0.f, 1.f - up * up));
	return {horizontal*std::cos(a),horizontal*std::sin(a),up};
}

void buildCurvedBranch(const Node &parent, Node &child, float azimuth,
		float length, float child_share) {
	const std::size_t count = 1u
			+ static_cast<std::size_t>(5.f * std::sqrt(child_share * 3.0)); // straighter terminal twigs
	Vec3 point = parent.position;
	Vec3 direction = parent.direction;
	child.branch_segments.clear();
	for (std::size_t i = 0; i < count; ++i) {
		const Vec3 target = randomUpwardDirection(child, azimuth,
				static_cast<std::uint32_t>(i));
		// Smooth steering changes direction at every segment without allowing downward growth.
		const float steering = .32f + .60f * std::sqrt(child_share);
		direction = normalize(
				add(scale(direction, 1.f - steering), scale(target, steering)));
		if (direction.z < .08f)
			direction = normalize( { direction.x, direction.y, .08f });
		point = add(point,
				scale(direction, length / static_cast<float>(count)));
		child.branch_segments.push_back(point);
	}
	child.position = point;
	child.direction = direction;
}
void placeHemisphere(Node &node, float begin, float end,
		const LayoutOptions &opt, std::size_t leaves) {
	float cursor = begin;
	for (auto &child : node.children) {
		const float share = (end - begin)
				* static_cast<float>(child->leaf_count)
				/ static_cast<float>(node.leaf_count);
		const float child_share = static_cast<float>(child->leaf_count)
				/ static_cast<float>(std::max<std::size_t>(1, leaves));
		buildCurvedBranch(node, *child, cursor + share * .5f,
				LayoutOptions::radius * (.38f + .36f * std::sqrt(child_share)),
				child_share);
		child->branch_radius = branchRadius(*child, leaves);
		placeHemisphere(*child, cursor, cursor + share, opt, leaves);
		cursor += share;
	}
}
} // namespace

void layout(Node &root, const LayoutOptions &o) {
	const std::size_t leaves = measure(root, 0);
	root.trunk_base = { 0.f, 0.f, 0.f };
	root.position = { 0.f, 0.f, LayoutOptions::radius * .22f };
	root.direction = { 0.f, 0.f, 1.f };
	root.has_trunk = true;
	root.branch_radius = std::max(.65f, branchRadius(root, leaves));
	placeHemisphere(root, 0.f, kPi * 2.f, o, leaves);
}
} // namespace mindmap
