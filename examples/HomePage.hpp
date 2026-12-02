#pragma once

#include "novaui/TextBuilder.hpp"
#include "novaui/nodes/Column.hpp"
#include "novaui/nodes/Row.hpp"

#include <memory>

using namespace NovaUI;

inline std::unique_ptr<Node> HomePage() {
  return Column(
      10,
      Text("Salam").SetColor("#FFFFFF").SetBackgroundColor("#2563EB").Build(),
      Text("Sagol").SetColor("#FFFFFF").SetBackgroundColor("#16A34A").Build(),
      Text("Hello").SetColor("#FFFFFF").SetBackgroundColor("#DC2626").Build());
}
