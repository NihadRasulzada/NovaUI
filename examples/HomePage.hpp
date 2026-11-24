#include <memory>
#include <novaui/Column.hpp>
#include <novaui/Node.hpp>
#include <novaui/Row.hpp>
#include <novaui/Text.hpp>

using namespace NovaUI;

inline std::shared_ptr<Node> HomePage() {
  return Text("Hello World", {.font_family = "Arial", .font_size = 24});
}
