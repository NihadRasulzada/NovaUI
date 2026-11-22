#include <memory>
#include <novaui/Column.hpp>
#include <novaui/Node.hpp>
#include <novaui/Row.hpp>
#include <novaui/Text.hpp>

using namespace NovaUI;

inline std::shared_ptr<NovaUI::Node> HomePage() {
  return Row({Text("Salam"), Text("Sagolll"), Text("Necesen")});
  // return Text("Sagoll");
}
