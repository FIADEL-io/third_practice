#pragma once

#include "instruction.hpp"

#include <cstdint>
#include <vector>

namespace uvm {

class Machine {
 public:
  void load_code(const std::vector<uint8_t>& code);
  void run();
  int32_t word(int addr) const;
  const std::vector<int32_t>& data() const;
  size_t stack_size() const;

 private:
  void push(int32_t value);
  int32_t pop();
  void check_addr(int64_t addr) const;
  void exec(const Instruction& ins);
  void exec_load();
  void exec_store(int32_t offset);
  void exec_sgn(int32_t offset);

  std::vector<uint8_t> code_;
  std::vector<int32_t> data_;
  std::vector<int32_t> stack_;
  size_t pc_ = 0;
};

}
