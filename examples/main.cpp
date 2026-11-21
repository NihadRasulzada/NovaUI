#include "HomePage.hpp"
#include <novaui/Application.hpp>

int main() {
  NovaUI::Application app;

  app.SetRoot(HomePage);

  app.Run();
}
