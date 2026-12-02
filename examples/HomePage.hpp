

#pragma once

#include "novaui/ButtonBuilder.hpp"
#include "novaui/TextBuilder.hpp"
#include "novaui/nodes/Column.hpp"
#include "novaui/nodes/Row.hpp"

using namespace NovaUI;

inline std::unique_ptr<Node> HomePage() {
  return Column(
      24,

      // Header
      Row(30,

          Text("NOVA")
              .SetColor("#FFFFFF")
              .SetBackgroundColor("#171717")
              .Build(),

          Text("Home").SetColor("#A3A3A3").Build(),

          Text("Components").SetColor("#A3A3A3").Build(),

          Text("Documentation").SetColor("#A3A3A3").Build(),

          Button("Get Started")
              .SetColor("#FFFFFF")
              .SetBackgroundColor("#6366F1")
              .Build()),

      // Hero section
      Column(12,

             Text("BUILD SOMETHING BEAUTIFUL").SetColor("#818CF8").Build(),

             Text("Native UI.\nUnlimited Possibilities.")
                 .SetColor("#F8FAFC")
                 .Build(),

             Text("A lightweight C++ UI library designed for developers "
                  "who want complete control over their interfaces.")
                 .SetColor("#94A3B8")
                 .Build(),

             Row(12,

                 Button("Explore Components")
                     .SetColor("#FFFFFF")
                     .SetBackgroundColor("#6366F1")
                     .Build(),

                 Button("View Documentation")
                     .SetColor("#E2E8F0")
                     .SetBackgroundColor("#262626")
                     .SetBorder(1, "#404040")
                     .Build())),

      // Statistics
      Row(40,

          Column(6, Text("100%").SetColor("#FFFFFF").Build(),

                 Text("Native C++").SetColor("#737373").Build()),

          Column(6, Text("X11").SetColor("#FFFFFF").Build(),

                 Text("Linux Native").SetColor("#737373").Build()),

          Column(6, Text("FreeType").SetColor("#FFFFFF").Build(),

                 Text("Font Rendering").SetColor("#737373").Build())),

      // Features
      Column(
          16,

          Text("Why NovaUI?").SetColor("#FFFFFF").Build(),

          Row(20,

              Column(8, Text("01 / PERFORMANCE").SetColor("#818CF8").Build(),

                     Text("Lightweight").SetColor("#FFFFFF").Build(),

                     Text("Built with native C++ and minimal dependencies.")
                         .SetColor("#A3A3A3")
                         .Build()),

              Column(8, Text("02 / ARCHITECTURE").SetColor("#818CF8").Build(),

                     Text("Modular").SetColor("#FFFFFF").Build(),

                     Text("A clean component-based architecture.")
                         .SetColor("#A3A3A3")
                         .Build()),

              Column(8, Text("03 / RENDERING").SetColor("#818CF8").Build(),

                     Text("Custom Rendering").SetColor("#FFFFFF").Build(),

                     Text("Control every pixel of your interface.")
                         .SetColor("#A3A3A3")
                         .Build()))),

      // Footer
      Text("NOVAUI  /  BUILT FOR DEVELOPERS").SetColor("#525252").Build());
}
