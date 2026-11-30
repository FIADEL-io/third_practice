#include "assembler.hpp"
#include "files.hpp"
#include "instruction.hpp"
#include "machine.hpp"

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

void test_copy_and_errors() {
  std::string text = uvm::read_text("examples/copy_array.asm");
  std::vector<uint8_t> code =
      uvm::encode_program(uvm::parse_program(text));
  uvm::Machine machine;
  machine.load_code(code);
  machine.run();
  const int want[] = {10, 20, 30, 40, 50};
  bool source_ok = true;
  bool dest_ok = true;
  for (int i = 0; i < 5; ++i) {
    if (machine.word(i) != want[i]) {
      source_ok = false;
    }
    if (machine.word(16 + i) != want[i]) {
      dest_ok = false;
    }
  }
  expect(source_ok && machine.stack_size() == 0, "copy source");
  expect(dest_ok, "copy destination");

  bool threw = false;
  try {
    uvm::Machine empty;
    empty.load_code(uvm::encode_program(
        {uvm::Instruction{uvm::Op::Load, 0}}));
    empty.run();
  } catch (const std::exception&) {
    threw = true;
  }
  expect(threw, "empty stack fails");
}

void test_sgn() {
  std::string text = uvm::read_text("examples/sgn_demo.asm");
  uvm::Machine machine;
  machine.load_code(uvm::encode_program(uvm::parse_program(text)));
  machine.run();
  expect(machine.word(0) == 5 && machine.word(1) == 0 &&
             machine.word(2) == -6,
         "sgn source");
  expect(machine.word(10) == 1 && machine.word(11) == 0 &&
             machine.word(12) == -1 && machine.stack_size() == 0,
         "sgn result");
}

void expect_words(
    const uvm::Machine& machine,
    int start,
    const int* want,
    int count,
    const std::string& name) {
  bool ok = machine.stack_size() == 0;
  for (int i = 0; i < count; ++i) {
    if (machine.word(start + i) != want[i]) {
      ok = false;
    }
  }
  expect(ok, name);
}

void test_vector(const std::string& path, const int* source) {
  uvm::Machine machine;
  machine.load_code(uvm::encode_program(
      uvm::parse_program(uvm::read_text(path))));
  machine.run();
  expect_words(machine, 0, source, 6, path + " source");
  int signs[6];
  for (int i = 0; i < 6; ++i) {
    if (source[i] > 0) {
      signs[i] = 1;
    } else if (source[i] < 0) {
      signs[i] = -1;
    } else {
      signs[i] = 0;
    }
  }
  expect_words(machine, 6, signs, 6, path + " signs");
}

void test_vectors() {
  const int temperature[] = {4, -2, 0, 7, -9, 1};
  const int balance[] = {-8, 3, 3, 0, -1, 12};
  const int sensor[] = {0, 0, 0, 1, -5, 2};
  test_vector("examples/vector_temperature.asm", temperature);
  test_vector("examples/vector_balance.asm", balance);
  test_vector("examples/vector_sensor.asm", sensor);
}

}  // namespace

int main() {
  test_spec_fields();
  test_spec_bytes();
  test_bad_line();
  test_copy_and_errors();
  test_sgn();
  test_vectors();
  if (g_failed != 0) {
    std::cerr << g_failed << " failed\n";
    return 1;
  }
  std::cout << "all tests passed\n";
  return 0;
}
