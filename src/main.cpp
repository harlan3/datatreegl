#include "layout.hpp"
#include "mindmap.hpp"
#include "renderer.hpp"
#include <exception>
#include <iostream>
#include <string>
namespace { void usage(const char* p) { std::cerr << "Usage: " << p << " -f map.mm\n"; } }
int main(int argc, char** argv) {
  std::string input; mindmap::LayoutOptions options;
  try {
    for (int i=1;i<argc;++i) { const std::string a=argv[i];
      if ((a=="-f") && i+1<argc) input=argv[++i];
      else if (a=="--help" || a=="-h") { usage(argv[0]); return 0; }
      else throw std::runtime_error("invalid option: "+a);
    }
    if(input.empty()){usage(argv[0]);return 2;}
    auto root=mindmap::loadFreeMind(input); mindmap::layout(*root,options);
    std::cout << "Loaded " << mindmap::countNodes(*root) << " FreeMind nodes.\n";
    mindmap::Renderer(*root,true).run(argc,argv,"FreeMind Tree Viewer");
  } catch(const std::exception& e) { std::cerr << "Error: " << e.what() << '\n'; return 1; }
}
