#pragma once

#include "opcodes.hpp"

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace uvm {

enum class Op { Push, Load, Store, Sgn };

struct Instruction {
  Op op;
  int32_t extra;
};

std::array<uint8_t, kInstrBytes> encode(const Instruction& ins);
Instruction decode(const uint8_t* bytes);
std::vector<uint8_t> encode_program(
    const std::vector<Instruction>& program);
std::string format_fields(const Instruction& ins);
std::string format_bytes(const std::array<uint8_t, kInstrBytes>& bytes);

}
