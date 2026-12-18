#include "mindmap.hpp"
#include <stdexcept>
#include <tinyxml2.h>

namespace mindmap {
namespace {
std::size_t generated_id = 0;
std::string attribute(const tinyxml2::XMLElement& element, const char* name) {
  const char* value = element.Attribute(name);
  return value ? value : "";
}
std::unique_ptr<Node> parseNode(const tinyxml2::XMLElement& xml, Node* parent) {
  auto node = std::make_unique<Node>();
  node->parent = parent;
  node->id = attribute(xml, "ID");
  node->text = attribute(xml, "TEXT");
  if (node->id.empty()) node->id = "auto_" + std::to_string(generated_id++);
  if (node->text.empty()) node->text = node->id;
  // Preserve the order in the .mm file (unlike the former insert-at-beginning parser).
  for (auto* child = xml.FirstChildElement("node"); child; child = child->NextSiblingElement("node"))
    node->children.push_back(parseNode(*child, node.get()));
  return node;
}
}
std::unique_ptr<Node> loadFreeMind(const std::string& path) {
  tinyxml2::XMLDocument document;
  if (document.LoadFile(path.c_str()) != tinyxml2::XML_SUCCESS)
    throw std::runtime_error("cannot parse FreeMind file '" + path + "': " + document.ErrorStr());
  const auto* map = document.FirstChildElement("map");
  if (!map) throw std::runtime_error("FreeMind document has no <map> element");
  const auto* root = map->FirstChildElement("node");
  if (!root) throw std::runtime_error("FreeMind document has no root <node> element");
  generated_id = 0;
  return parseNode(*root, nullptr);
}
std::size_t countNodes(const Node& node) noexcept {
  std::size_t total = 1;
  for (const auto& child : node.children) total += countNodes(*child);
  return total;
}
} // namespace mindmap
