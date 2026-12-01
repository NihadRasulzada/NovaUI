#pragma once

#include "novaui/Column.hpp"
#include "novaui/Row.hpp"
#include "novaui/TextBuilder.hpp"

#include <memory>

using namespace NovaUI;

inline std::unique_ptr<Node> HomePage() {
  return Column(
      10,
      Text("Salam").SetColor("#FFFFFF").SetBackgroundColor("#2563EB").Build(),
      Text("Sagol").SetColor("#FFFFFF").SetBackgroundColor("#16A34A").Build(),
      Text("Hello").SetColor("#FFFFFF").SetBackgroundColor("#DC2626").Build());
}
