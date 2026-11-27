#include <memory>
#include <novaui/Column.hpp>
#include <novaui/Node.hpp>
#include <novaui/Row.hpp>
#include <novaui/Text.hpp>

using namespace NovaUI;

inline std::shared_ptr<Node> HomePage() { return Text("Salam Dünya!"); }
