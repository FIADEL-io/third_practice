#pragma once

#include <cstdint>

namespace uvm {

constexpr int kInstrBytes = 5;
constexpr int kDataWords = 1024;
constexpr int kStackLimit = 1024;
constexpr int kConstBits = 23;
constexpr int kOffsetBits = 10;
constexpr uint32_t kOpcodeMask = 0xFu;
constexpr uint32_t kConstMask = (1u << kConstBits) - 1u;
constexpr uint32_t kOffsetMask = (1u << kOffsetBits) - 1u;
constexpr uint32_t kConstSignBit = 1u << (kConstBits - 1);
constexpr int32_t kConstMin = -(1 << (kConstBits - 1));
constexpr int32_t kConstMax = (1 << (kConstBits - 1)) - 1;
constexpr int kOpcodeShift = 4;
constexpr int kPushHighBit = kOpcodeShift + kConstBits;
constexpr int kOffsetHighBit = kOpcodeShift + kOffsetBits;

constexpr uint32_t kOpcodePush = 0;
constexpr uint32_t kOpcodeLoad = 10;
constexpr uint32_t kOpcodeStore = 15;
constexpr uint32_t kOpcodeSgn = 5;

}
