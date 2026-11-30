#include "console.hpp"
#include "files.hpp"
#include "machine.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

namespace {

void print_usage() {
  std::cerr << "использование: uvm_vm <вход.bin> <дамп.csv> "
            << "<адрес_от> <адрес_до>\n";
}

int parse_addr(const std::string& text) {
  std::size_t used = 0;
  int value = std::stoi(text, &used, 10);
  if (used != text.size()) {
    throw std::runtime_error("адрес не число: " + text);
  }
  return value;
}

}  // namespace

int main(int argc, char** argv) {
  uvm::setup_console();
  if (argc != 5) {
    print_usage();
    return 1;
  }
  try {
    std::vector<uint8_t> code = uvm::read_binary(argv[1]);
    int start = parse_addr(argv[3]);
    int end = parse_addr(argv[4]);
    uvm::Machine machine;
    machine.load_code(code);
    machine.run();
    uvm::write_dump(argv[2], machine.data(), start, end);
  } catch (const std::exception& ex) {
    std::cerr << ex.what() << "\n";
    return 1;
  }
  return 0;
}
