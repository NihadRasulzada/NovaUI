#pragma once

#include "../../Node.hpp"
#include "../../style/BorderStyle.hpp"
#include "../Button.hpp"

#include <algorithm>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

namespace NovaUI {

class ButtonBuilder {
public:
  explicit ButtonBuilder(std::string text) : m_text(std::move(text)) {}

  ButtonBuilder &&SetColor(const std::string &hex) {
    m_foregroundColor = ParseColor(hex);
    return std::move(*this);
  }

  ButtonBuilder &&SetBackgroundColor(const std::string &hex) {
    m_backgroundColor = ParseColor(hex);
    return std::move(*this);
  }

  ButtonBuilder &&SetBorder(int width, const std::string &hex) {
    if (width < 0)
      throw std::invalid_argument("Border width cannot be negative.");

    m_borderStyle.width = width;
    m_borderStyle.color = ParseColor(hex);

    return std::move(*this);
  }

  ButtonBuilder &&SetPadding(int padding) {
    if (padding < 0)
      throw std::invalid_argument("Padding cannot be negative.");

    m_padding = padding;
    return std::move(*this);
  }

  ButtonBuilder &&SetMargin(int margin) {
    if (margin < 0)
      throw std::invalid_argument("Margin cannot be negative.");

    m_margin = margin;
    return std::move(*this);
  }

  ButtonBuilder &&OnClick(std::function<void()> callback) {
    m_onClick = std::move(callback);
    return std::move(*this);
  }

  std::unique_ptr<Node> Build() && {
    auto node = std::make_unique<ButtonNode>(std::move(m_text));

    node->SetForegroundColor(m_foregroundColor);
    node->SetBackgroundColor(m_backgroundColor);
    node->SetBorder(m_borderStyle);

    node->SetPadding(m_padding);
    node->SetMargin(m_margin);
    node->SetOnClick(std::move(m_onClick));

    return node;
  }

private:
  static Color ParseColor(const std::string &hex) {
    if (hex.size() != 7 || hex[0] != '#')
      throw std::invalid_argument("Invalid HEX color format");

    size_t parsed = 0;
    unsigned int value = std::stoul(hex.substr(1), &parsed, 16);

    if (parsed != 6)
      throw std::invalid_argument("Invalid HEX color format");

    return {static_cast<uint8_t>((value >> 16) & 0xFF),
            static_cast<uint8_t>((value >> 8) & 0xFF),
            static_cast<uint8_t>(value & 0xFF)};
  }

private:
  std::string m_text;

  std::function<void()> m_onClick;

  Color m_foregroundColor{255, 255, 255};
  Color m_backgroundColor{37, 99, 235};

  BorderStyle m_borderStyle{};

  int m_padding = 0;
  int m_margin = 0;
};

inline ButtonBuilder Button(std::string text) {
  return ButtonBuilder(std::move(text));
}

} // namespace NovaUI
