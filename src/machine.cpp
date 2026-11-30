#include "machine.hpp"

#include <stdexcept>

namespace uvm {
namespace {

int32_t sign_of(int32_t value) {
  if (value > 0) {
    return 1;
  }
  if (value < 0) {
    return -1;
  }
  return 0;
}

}  // namespace

void Machine::load_code(const std::vector<uint8_t>& code) {
  code_ = code;
  data_.assign(static_cast<size_t>(kDataWords), 0);
  stack_.clear();
  pc_ = 0;
}

void Machine::run() {
  if (code_.size() % static_cast<size_t>(kInstrBytes) != 0) {
    throw std::runtime_error("размер кода не кратен 5 байтам");
  }
  pc_ = 0;
  while (pc_ < code_.size()) {
    Instruction ins = decode(code_.data() + pc_);
    pc_ += static_cast<size_t>(kInstrBytes);
    exec(ins);
  }
}

int32_t Machine::word(int addr) const {
  check_addr(addr);
  return data_[static_cast<size_t>(addr)];
}

const std::vector<int32_t>& Machine::data() const {
  return data_;
}

size_t Machine::stack_size() const {
  return stack_.size();
}

void Machine::push(int32_t value) {
  if (stack_.size() >= static_cast<size_t>(kStackLimit)) {
    throw std::runtime_error("переполнение стека");
  }
  stack_.push_back(value);
}

int32_t Machine::pop() {
  if (stack_.empty()) {
    throw std::runtime_error("стек пуст");
  }
  int32_t value = stack_.back();
  stack_.pop_back();
  return value;
}

void Machine::check_addr(int64_t addr) const {
  if (addr < 0 || addr >= kDataWords) {
    throw std::runtime_error("адрес вне памяти данных");
  }
}

void Machine::exec(const Instruction& ins) {
  if (ins.op == Op::Push) {
    push(ins.extra);
    return;
  }
  if (ins.op == Op::Load) {
    exec_load();
    return;
  }
  if (ins.op == Op::Store) {
    exec_store(ins.extra);
    return;
  }
  exec_sgn(ins.extra);
}

void Machine::exec_load() {
  int32_t addr = pop();
  check_addr(addr);
  push(data_[static_cast<size_t>(addr)]);
}

void Machine::exec_store(int32_t offset) {
  int32_t value = pop();
  int32_t base = pop();
  int64_t addr = static_cast<int64_t>(base) + offset;
  check_addr(addr);
  data_[static_cast<size_t>(addr)] = value;
}

void Machine::exec_sgn(int32_t offset) {
  int32_t base = pop();
  check_addr(base);
  int32_t source = data_[static_cast<size_t>(base)];
  int64_t dest = static_cast<int64_t>(base) + offset;
  check_addr(dest);
  data_[static_cast<size_t>(dest)] = sign_of(source);
}

}  // namespace uvm
