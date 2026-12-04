#pragma once

#include "INodeRenderPort.hpp"
#include "novaui/NodeData.hpp"
#include "style/BoxStyle.hpp"
#include <stdexcept>

namespace NovaUI {

class Node {
public:
  virtual ~Node() = default;

  virtual void Render(INodeRenderPort &renderer) = 0;
  virtual LayoutMetrics Layout() = 0;

  Node &SetPadding(int padding) {
    if (padding < 0)
      throw std::invalid_argument("Padding cannot be negative.");

    m_boxStyle.padding = padding;
    return *this;
  }

  Node &SetMargin(int margin) {
    if (margin < 0)
      throw std::invalid_argument("Margin cannot be negative.");

    m_boxStyle.margin = margin;
    return *this;
  }

  int GetPadding() const noexcept { return m_boxStyle.padding; }

  int GetMargin() const noexcept { return m_boxStyle.margin; }

  // baselineY node-un content baseline koordinatıdır.
  virtual void Arrange(int x, int baselineY) {
    m_x = x + GetMargin();
    m_y = baselineY;
  }

  virtual bool HandleMouseClick(int x, int y) { return false; }

protected:
  // Content ölçülərini padding, border və margin nəzərə
  // alınmaqla node-un ümumi ölçülərinə çevirir.
  LayoutMetrics ApplyBoxModel(LayoutMetrics content,
                              int borderWidth = 0) const {
    if (borderWidth < 0)
      throw std::invalid_argument("Border width cannot be negative.");

    const int inset = GetPadding() + borderWidth + GetMargin();

    content.width += inset * 2;
    content.height += inset * 2;
    content.ascent += inset;
    content.descent += inset;

    return content;
  }

protected:
  int m_x = 0;
  int m_y = 0;

  BoxStyle m_boxStyle{};
};

} // namespace NovaUI
