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
#include "mindmap.hpp"
#include <string>
namespace mindmap {
class Renderer {
public:
	Renderer(const Node &root, bool tapered_branches) :
			root_(root), tapered_branches_(tapered_branches) {
	}
	void run(int argc, char **argv, const std::string &window_title);
	const Node& root() const noexcept {
		return root_;
	}
	bool taperedBranches() const noexcept;
private:
	const Node &root_;
	bool tapered_branches_;
};
} // namespace mindmap
