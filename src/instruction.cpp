#include "instruction.hpp"

namespace uvm {

std::string format_fields(const Instruction& ins) {
  if (ins.op == Op::Push) {
    return "A=" + std::to_string(kOpcodePush) +
           ", B=" + std::to_string(ins.extra);
  }
  if (ins.op == Op::Load) {
    return "A=" + std::to_string(kOpcodeLoad);
  }
  if (ins.op == Op::Store) {
    return "A=" + std::to_string(kOpcodeStore) +
           ", B=" + std::to_string(ins.extra);
  }
  return "A=" + std::to_string(kOpcodeSgn) +
         ", B=" + std::to_string(ins.extra);
}

}  // namespace uvm
