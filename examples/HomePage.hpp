#pragma once

#include "novaui/nodes/Column.hpp"
#include "novaui/nodes/Row.hpp"
#include "novaui/nodes/builder/ButtonBuilder.hpp"
#include "novaui/nodes/builder/TextBuilder.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <utility>

using namespace NovaUI;

// --------------------------------------------------
// Reusable components
// --------------------------------------------------

inline std::unique_ptr<Node> NavItem(std::string text) {
  return Text(std::move(text)).SetColor("#64748B").Build();
}

inline std::unique_ptr<Node> PrimaryButton(std::string text) {
  return Button(std::move(text))
      .SetColor("#FFFFFF")
      .SetBackgroundColor("#4F46E5")
      .SetPadding(12)
      .SetBorder(1, "#4F46E5")
      .OnClick([]() { std::cout << "Button Clicked" << std::endl; })
      .Build();
}

inline std::unique_ptr<Node> SecondaryButton(std::string text) {
  return Button(std::move(text))
      .SetColor("#334155")
      .SetBackgroundColor("#F1F5F9")
      .SetPadding(12)
      .SetBorder(1, "#E2E8F0")
      .Build();
}

inline std::unique_ptr<Node> Feature(std::string number, std::string title,
                                     std::string description) {
  return Column(12,

                Text(std::move(number)).SetColor("#6366F1").Build(),

                Text(std::move(title)).SetColor("#0F172A").Build(),

                Text(std::move(description)).SetColor("#64748B").Build());
}

inline std::unique_ptr<Node> Stat(std::string value, std::string label) {
  return Column(8,

                Text(std::move(value)).SetColor("#0F172A").Build(),

                Text(std::move(label)).SetColor("#94A3B8").Build());
}

// --------------------------------------------------
// Homepage
// --------------------------------------------------

inline std::unique_ptr<Node> HomePage() {

  // Navigation
  auto navigation =
      Row(32,

          Text("NOVA")
              .SetColor("#FFFFFF")
              .SetBackgroundColor("#111827")
              .SetPadding(10)
              .Build(),

          NavItem("Home"), NavItem("Components"), NavItem("Documentation"),
          NavItem("Architecture"),

          SecondaryButton("GitHub"), PrimaryButton("Get Started"));

  // Hero
  auto hero =
      Column(16,

             Text("NATIVE C++ UI FRAMEWORK").SetColor("#6366F1").Build(),

             Text("Build native interfaces.\n"
                  "Own every pixel.")
                 .SetColor("#0F172A")
                 .Build(),

             Text("A lightweight C++ UI library designed for developers\n"
                  "who want complete control over their interfaces.\n"
                  "No browser engine. No unnecessary dependencies.")
                 .SetColor("#64748B")
                 .Build(),

             Row(16,

                 PrimaryButton("Explore Components"),
                 SecondaryButton("Read Documentation")));

  // Statistics
  auto statistics =
      Row(80,

          Stat("100%", "Native C++"), Stat("X11", "Linux Native"),
          Stat("FreeType", "Font Rendering"), Stat("Minimal", "Dependencies"));

  // Section heading
  auto featureHeading =
      Column(10,

             Text("WHY NOVAUI?").SetColor("#6366F1").Build(),

             Text("Everything you need.\nNothing you don't.")
                 .SetColor("#0F172A")
                 .Build(),

             Text("A simple architecture with complete control "
                  "over the rendering pipeline.")
                 .SetColor("#64748B")
                 .Build());

  // Features
  auto features = Row(48,

                      Feature("01 / PERFORMANCE", "Lightweight",
                              "Native C++ architecture.\n"
                              "Designed for low CPU and\n"
                              "memory consumption."),

                      Feature("02 / ARCHITECTURE", "Modular",
                              "Independent UI components.\n"
                              "Clear responsibilities and\n"
                              "maintainable code."),

                      Feature("03 / RENDERING", "Pixel Control",
                              "Custom rendering pipeline.\n"
                              "Control every pixel of your\n"
                              "interface."));

  // Code example
  auto codeExample = Text("auto page = Column(24,\n"
                          "    Text(\"Hello NovaUI\")\n"
                          "        .SetColor(\"#0F172A\")\n"
                          "        .Build(),\n"
                          "\n"
                          "    Button(\"Get Started\")\n"
                          "        .SetPadding(12)\n"
                          "        .Build()\n"
                          ");")
                         .SetColor("#E2E8F0")
                         .SetBackgroundColor("#111827")
                         .SetPadding(20)
                         .SetBorder(1, "#334155")
                         .Build();

  auto codeSection = Row(
      48,

      Column(14,

             Text("DEVELOPER EXPERIENCE").SetColor("#6366F1").Build(),

             Text("Simple API.\nPowerful control.").SetColor("#0F172A").Build(),

             Text("Build interfaces using expressive C++ APIs.\n"
                  "Compose components with Row and Column.\n"
                  "Customize every element with builders.")
                 .SetColor("#64748B")
                 .Build(),

             PrimaryButton("Start Building")),

      std::move(codeExample));

  // Final call to action
  auto callToAction =
      Column(14,

             Text("YOUR INTERFACE. YOUR RULES.").SetColor("#6366F1").Build(),

             Text("Create something remarkable.").SetColor("#0F172A").Build(),

             Text("Start building lightweight native interfaces "
                  "with NovaUI.")
                 .SetColor("#64748B")
                 .Build(),

             PrimaryButton("Explore NovaUI"));

  // Footer
  auto footer = Text("NOVAUI  /  BUILT WITH C++  /  LINUX NATIVE")
                    .SetColor("#94A3B8")
                    .Build();

  // Page composition
  auto page = Column(48,

                     std::move(navigation), std::move(hero),
                     std::move(statistics), std::move(featureHeading),
                     std::move(features), std::move(codeSection),
                     std::move(callToAction), std::move(footer));

  page->SetPadding(48);

  return page;
}
