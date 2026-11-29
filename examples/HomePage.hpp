#pragma once

#include "novaui/Column.hpp"
#include "novaui/Row.hpp"
#include "novaui/Text.hpp"

#include <memory>

using namespace NovaUI;

inline std::shared_ptr<Node> HomePage() {
  return Column(
      {Text("Salam"), Text("Sagol"), Text("Hello"), Text("Son deneme")}, 10);
}
