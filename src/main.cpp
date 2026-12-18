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
#include "mindmap.hpp"
#include "renderer.hpp"
#include <exception>
#include <iostream>
#include <string>
namespace {
void usage(const char *p) {
	std::cerr << "Usage: " << p << " -f map.mm\n";
}
}
int main(int argc, char **argv) {
	std::string input;
	mindmap::LayoutOptions options;
	try {
		for (int i = 1; i < argc; ++i) {
			const std::string a = argv[i];
			if ((a == "-f") && i + 1 < argc)
				input = argv[++i];
			else if (a == "--help" || a == "-h") {
				usage(argv[0]);
				return 0;
			} else
				throw std::runtime_error("invalid option: " + a);
		}
		if (input.empty()) {
			usage(argv[0]);
			return 2;
		}
		auto root = mindmap::loadFreeMind(input);
		mindmap::layout(*root, options);
		std::cout << "Loaded " << mindmap::countNodes(*root)
				<< " FreeMind nodes.\n";
		mindmap::Renderer(*root, true).run(argc, argv, "FreeMind Tree Viewer");
	} catch (const std::exception &e) {
		std::cerr << "Error: " << e.what() << '\n';
		return 1;
	}
}
