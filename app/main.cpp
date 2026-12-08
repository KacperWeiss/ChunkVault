#include <iostream>
#include <string_view>

#include "chunkvault/version.h"

namespace {

void print_usage() {
  std::cout << "chunkvault " << chunkvault::version() << "\n"
            << "usage:\n"
            << "  chunkvault init    <repo>\n"
            << "  chunkvault backup  <repo> <source-dir>\n"
            << "  chunkvault restore <repo> <snapshot-id> <target-dir>\n"
            << "  chunkvault list    <repo>\n"
            << "  chunkvault verify  <repo>\n";
}

}  // namespace

int main(int argc, char* argv[]) {
  if (argc < 2) {
    print_usage();
    return 1;
  }
  const std::string_view command = argv[1];
  if (command == "--version") {
    std::cout << chunkvault::version() << "\n";
    return 0;
  }
  // TODO(day 1): dispatch init / backup / restore / list; see docs/PLAN.md.
  std::cerr << "unknown or not yet implemented command: " << command << "\n";
  print_usage();
  return 1;
}
