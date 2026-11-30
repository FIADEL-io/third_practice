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
  test_bad_line();
  if (g_failed != 0) {
    std::cerr << g_failed << " failed\n";
    return 1;
  }
  std::cout << "all tests passed\n";
  return 0;
}
