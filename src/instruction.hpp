#pragma once

#include "opcodes.hpp"

#include <cstdint>
#include <string>

namespace uvm {

enum class Op { Push, Load, Store, Sgn };

struct Instruction {
  Op op;
  int32_t extra;
};

std::string format_fields(const Instruction& ins);

}
