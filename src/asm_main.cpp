#include "assembler.hpp"
#include "console.hpp"
#include "files.hpp"

#include <iostream>
#include <sstream>
#include <string>

namespace {

void print_usage() {
  std::cerr << "использование: uvm_asm <вход.asm> <выход.txt> [--test]\n";
}

std::string fields_of(const std::vector<uvm::Instruction>& program) {
  std::ostringstream out;
  for (const uvm::Instruction& ins : program) {
    out << uvm::format_fields(ins) << "\n";
  }
  return out.str();
}

}  // namespace

int main(int argc, char** argv) {
  uvm::setup_console();
  if (argc != 3 && argc != 4) {
    print_usage();
    return 1;
  }
  bool test_mode = false;
  if (argc == 4) {
    if (std::string(argv[3]) != "--test") {
      print_usage();
      return 1;
    }
    test_mode = true;
  }
  try {
    std::vector<uvm::Instruction> program =
        uvm::parse_program(uvm::read_text(argv[1]));
    std::string fields = fields_of(program);
    uvm::write_text(argv[2], fields);
    if (test_mode) {
      std::cout << fields;
    }
    std::cout << "команд: " << program.size() << "\n";
  } catch (const std::exception& ex) {
    std::cerr << ex.what() << "\n";
    return 1;
  }
  return 0;
}
