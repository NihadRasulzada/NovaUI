#include "novaui/Text.hpp"
#include <iostream>
#include <string>

NovaUI::TextNode::TextNode(std::string text) : m_text(text) {}

void NovaUI::TextNode::Render() { std::cout << m_text << std::endl; }
