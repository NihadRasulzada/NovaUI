#pragma once

#include "novaui/Column.hpp"
#include "novaui/Row.hpp"
#include "novaui/Text.hpp"

#include <memory>

using namespace NovaUI;

inline std::unique_ptr<Node> HomePage() {
  return Column(10, Text("Salam"), Text("Sagol"), Text("Hello"),
                Text("Son deneme"));
}
