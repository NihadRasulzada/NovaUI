#include <memory>
#include <novaui/Column.hpp>
#include <novaui/Node.hpp>
#include <novaui/Row.hpp>
#include <novaui/Text.hpp>

using namespace NovaUI;

inline std::shared_ptr<NovaUI::Node> HomePage() {
  return Row(
      {Column({Text("1-1"), Text("1-2")}), Column({Text("2-1"), Text("2-2")})});
  // return Row({Text("Salam"), Text("Sagol")});
}
