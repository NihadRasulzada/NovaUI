#pragma once

#include "novaui/Column.hpp"
#include "novaui/Row.hpp"
#include "novaui/Text.hpp"

#include <memory>

using namespace NovaUI;

inline std::shared_ptr<Node> HomePage() {
  auto header = std::make_shared<RowNode>(std::vector<std::shared_ptr<Node>>{
      std::make_shared<TextNode>("NovaUI"),
      std::make_shared<TextNode>("Home"),
      std::make_shared<TextNode>("About"),
      std::make_shared<TextNode>("Contact"),
  });

  auto intro = std::make_shared<ColumnNode>(std::vector<std::shared_ptr<Node>>{
      std::make_shared<TextNode>("Welcome to NovaUI"),
      std::make_shared<TextNode>(
          "A native C++ UI toolkit built with X11 and FreeType."),
  });

  auto rowOne = std::make_shared<RowNode>(std::vector<std::shared_ptr<Node>>{
      std::make_shared<TextNode>("Column 1"),
      std::make_shared<TextNode>("Column 2"),
      std::make_shared<TextNode>("Column 3"),
  });

  auto rowTwo = std::make_shared<RowNode>(std::vector<std::shared_ptr<Node>>{
      std::make_shared<TextNode>("Short"),
      std::make_shared<TextNode>(
          "This is a longer text used to test row alignment."),
      std::make_shared<TextNode>("End"),
  });

  auto content =
      std::make_shared<ColumnNode>(std::vector<std::shared_ptr<Node>>{
          std::make_shared<TextNode>("Column Layout Test"),
          rowOne,
          rowTwo,
      });

  auto nestedLayout =
      std::make_shared<ColumnNode>(std::vector<std::shared_ptr<Node>>{
          std::make_shared<TextNode>("Nested Layout"),
          std::make_shared<RowNode>(std::vector<std::shared_ptr<Node>>{
              std::make_shared<ColumnNode>(std::vector<std::shared_ptr<Node>>{
                  std::make_shared<TextNode>("Left"),
                  std::make_shared<TextNode>("Left item 2"),
              }),
              std::make_shared<ColumnNode>(std::vector<std::shared_ptr<Node>>{
                  std::make_shared<TextNode>("Right"),
                  std::make_shared<TextNode>("Right item 2"),
              }),
          }),
      });

  return std::make_shared<ColumnNode>(std::vector<std::shared_ptr<Node>>{
      header,
      intro,
      content,
      nestedLayout,
  });
}
