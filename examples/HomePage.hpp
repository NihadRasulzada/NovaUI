#include <memory>
#include <novaui/Node.hpp>
#include <novaui/Text.hpp>

inline std::shared_ptr<NovaUI::Node> HomePage() {
  return NovaUI::Text("Salam");
}
