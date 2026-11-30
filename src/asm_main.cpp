#include "assembler.hpp"
#include "console.hpp"
#include "files.hpp"
#include "instruction.hpp"

#include <iostream>
#include <string>

namespace {

void print_usage() {
  std::cerr << "использование: uvm_asm <вход.asm> <выход.bin> [--test]\n";
}

void print_listing(const std::vector<uvm::Instruction>& program) {
  for (const uvm::Instruction& ins : program) {
    std::array<uint8_t, uvm::kInstrBytes> bytes = uvm::encode(ins);
    std::cout << uvm::format_fields(ins) << "\n";
    std::cout << uvm::format_bytes(bytes) << "\n";
  }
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
    std::vector<uint8_t> binary = uvm::encode_program(program);
    uvm::write_binary(argv[2], binary);
    if (test_mode) {
      print_listing(program);
    }
    std::cout << "байт: " << binary.size() << "\n";
  } catch (const std::exception& ex) {
    std::cerr << ex.what() << "\n";
    return 1;
  }
  return 0;
}
