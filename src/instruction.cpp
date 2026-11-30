#include "instruction.hpp"

#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace uvm {
namespace {

int32_t sign_extend_const(uint32_t raw) {
  raw &= kConstMask;
  if ((raw & kConstSignBit) != 0) {
    return static_cast<int32_t>(raw | ~kConstMask);
  }
  return static_cast<int32_t>(raw);
}

void check_range(const Instruction& ins) {
  if (ins.op == Op::Push) {
    if (ins.extra < kConstMin || ins.extra > kConstMax) {
      throw std::runtime_error("константа не помещается в 23 бита");
    }
    return;
  }
  if (ins.op == Op::Load) {
    if (ins.extra != 0) {
      throw std::runtime_error("у load не должно быть операнда");
    }
    return;
  }
  if (ins.extra < 0 ||
      static_cast<uint32_t>(ins.extra) > kOffsetMask) {
    throw std::runtime_error("смещение должно быть от 0 до 1023");
  }
}

uint64_t pack_bits(const Instruction& ins) {
  check_range(ins);
  if (ins.op == Op::Push) {
    uint32_t raw = static_cast<uint32_t>(ins.extra) & kConstMask;
    return static_cast<uint64_t>(raw) << kOpcodeShift;
  }
  if (ins.op == Op::Load) {
    return kOpcodeLoad;
  }
  uint32_t opcode = kOpcodeStore;
  if (ins.op == Op::Sgn) {
    opcode = kOpcodeSgn;
  }
  uint32_t offset = static_cast<uint32_t>(ins.extra) & kOffsetMask;
  return (static_cast<uint64_t>(offset) << kOpcodeShift) | opcode;
}

uint64_t read_bits(const uint8_t* bytes) {
  uint64_t bits = 0;
  for (int i = 0; i < kInstrBytes; ++i) {
    bits |= static_cast<uint64_t>(bytes[i]) << (8 * i);
  }
  return bits;
}

Instruction decode_push(uint64_t bits) {
  if ((bits >> kPushHighBit) != 0) {
    throw std::runtime_error("лишние биты в команде push");
  }
  uint32_t raw = static_cast<uint32_t>((bits >> kOpcodeShift) & kConstMask);
  return Instruction{Op::Push, sign_extend_const(raw)};
}

Instruction decode_offset(uint64_t bits, Op op) {
  if ((bits >> kOffsetHighBit) != 0) {
    throw std::runtime_error("лишние биты в команде");
  }
  uint32_t raw = static_cast<uint32_t>((bits >> kOpcodeShift) & kOffsetMask);
  return Instruction{op, static_cast<int32_t>(raw)};
}

}  // namespace

std::array<uint8_t, kInstrBytes> encode(const Instruction& ins) {
  uint64_t bits = pack_bits(ins);
  std::array<uint8_t, kInstrBytes> out{};
  for (int i = 0; i < kInstrBytes; ++i) {
    out[static_cast<size_t>(i)] =
        static_cast<uint8_t>((bits >> (8 * i)) & 0xFFu);
  }
  return out;
}

Instruction decode(const uint8_t* bytes) {
  uint64_t bits = read_bits(bytes);
  uint32_t opcode = static_cast<uint32_t>(bits & kOpcodeMask);
  if (opcode == kOpcodePush) {
    return decode_push(bits);
  }
  if (opcode == kOpcodeLoad) {
    if ((bits >> kOpcodeShift) != 0) {
      throw std::runtime_error("лишние биты в команде load");
    }
    return Instruction{Op::Load, 0};
  }
  if (opcode == kOpcodeStore) {
    return decode_offset(bits, Op::Store);
  }
  if (opcode == kOpcodeSgn) {
    return decode_offset(bits, Op::Sgn);
  }
  throw std::runtime_error("неизвестный код операции");
}

std::vector<uint8_t> encode_program(
    const std::vector<Instruction>& program) {
  std::vector<uint8_t> out;
  out.reserve(program.size() * static_cast<size_t>(kInstrBytes));
  for (const Instruction& ins : program) {
    std::array<uint8_t, kInstrBytes> bytes = encode(ins);
    out.insert(out.end(), bytes.begin(), bytes.end());
  }
  return out;
}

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

std::string format_bytes(const std::array<uint8_t, kInstrBytes>& bytes) {
  std::ostringstream out;
  out << std::hex << std::uppercase << std::setfill('0');
  for (size_t i = 0; i < bytes.size(); ++i) {
    if (i != 0) {
      out << ", ";
    }
    out << "0x" << std::setw(2) << static_cast<int>(bytes[i]);
  }
  return out.str();
}

}  // namespace uvm
