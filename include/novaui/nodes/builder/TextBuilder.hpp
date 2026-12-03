#pragma once

#include "../../Node.hpp"
#include "../../style/BorderStyle.hpp"
#include "../Text.hpp"
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
namespace NovaUI {
class TextBuilder {
public:
  explicit TextBuilder(std::string text) : m_text(std::move(text)) {}

  TextBuilder &&SetColor(const std::string &hex) {
    if (hex.size() != 7 || hex[0] != '#') {
      throw std::invalid_argument("Invalid HEX color format");
    }

    unsigned int value = std::stoul(hex.substr(1), nullptr, 16);

    m_foregroundColor.r = (value >> 16) & 0xFF;
    m_foregroundColor.g = (value >> 8) & 0xFF;
    m_foregroundColor.b = value & 0xFF;

    return std::move(*this);
  }

  TextBuilder &&SetBackgroundColor(const std::string &hex) {
    if (hex.size() != 7 || hex[0] != '#') {
      throw std::invalid_argument("Invalid HEX color format");
    }

    unsigned int value = std::stoul(hex.substr(1), nullptr, 16);

    m_backgroundColor.r = (value >> 16) & 0xFF;
    m_backgroundColor.g = (value >> 8) & 0xFF;
    m_backgroundColor.b = value & 0xFF;

    return std::move(*this);
  }

  TextBuilder &&SetBorder(const int width, const std::string hex) {
    if (hex.size() != 7 || hex[0] != '#') {
      throw std::invalid_argument("Invalid HEX color format");
    }

    unsigned int value = std::stoul(hex.substr(1), nullptr, 16);

    m_borderStyle.color.r = (value >> 16) & 0xFF;
    m_borderStyle.color.g = (value >> 8) & 0xFF;
    m_borderStyle.color.b = value & 0xFF;

    m_borderStyle.width = width;

    return std::move(*this);
  }

  TextBuilder &&SetMargin(int margin) {
    m_margin = margin;
    return std::move(*this);
  }

  TextBuilder &&SetPadding(int padding) {
    m_padding = padding;
    return std::move(*this);
  }

  std::unique_ptr<Node> Build() && {
    auto node = std::make_unique<TextNode>(std::move(m_text));
    node->SetForegroundColor(m_foregroundColor);
    node->SetBackgroundColor(m_backgroundColor);
    node->SetBorder(m_borderStyle);
    node->SetMargin(m_margin);
    node->SetPadding(m_padding);
    return node;
  }

private:
  std::string m_text;
  Color m_foregroundColor{0, 0, 0};
  Color m_backgroundColor{255, 255, 255};
  BorderStyle m_borderStyle{};
  int m_padding = 0;
  int m_margin = 0;
};

inline TextBuilder Text(std::string text) {
  return TextBuilder(std::move(text));
}
} // namespace NovaUI
