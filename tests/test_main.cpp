#include "assembler.hpp"
#include "files.hpp"
#include "instruction.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace {

int g_failed = 0;

void expect(bool ok, const std::string& name) {
  if (ok) {
    std::cout << "ok " << name << "\n";
    return;
  }
  std::cerr << "FAIL " << name << "\n";
  ++g_failed;
}

void test_spec_fields() {
  std::string text = uvm::read_text("examples/spec.asm");
  std::vector<uvm::Instruction> program = uvm::parse_program(text);
  expect(program.size() == 4, "spec count");
  expect(uvm::format_fields(program[0]) == "A=0, B=835", "push fields");
  expect(uvm::format_fields(program[1]) == "A=10", "load fields");
  expect(uvm::format_fields(program[2]) == "A=15, B=260", "store fields");
  expect(uvm::format_fields(program[3]) == "A=5, B=134", "sgn fields");
}

void test_spec_bytes() {
  std::string text = uvm::read_text("examples/spec.asm");
  std::vector<uint8_t> code =
      uvm::encode_program(uvm::parse_program(text));
  const uint8_t want[] = {
      0x30, 0x34, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00,
      0x4F, 0x10, 0x00, 0x00, 0x00, 0x65, 0x08, 0x00, 0x00, 0x00};
  expect(code.size() == sizeof(want), "spec binary size");
  expect(code == std::vector<uint8_t>(want, want + sizeof(want)),
         "spec binary");
  expect(uvm::format_bytes(uvm::encode(uvm::Instruction{uvm::Op::Push, 835})) ==
             "0x30, 0x34, 0x00, 0x00, 0x00",
         "push byte text");
}

void test_bad_line() {
  bool threw = false;
  try {
    uvm::parse_program("store\n");
  } catch (const std::exception&) {
    threw = true;
  }
  expect(threw, "store without offset fails");
}

}  // namespace

int main() {
  test_spec_fields();
  test_spec_bytes();
  test_bad_line();
  if (g_failed != 0) {
    std::cerr << g_failed << " failed\n";
    return 1;
  }
  std::cout << "all tests passed\n";
  return 0;
}
