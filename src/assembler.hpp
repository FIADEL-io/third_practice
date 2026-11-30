#pragma once

#include "instruction.hpp"

#include <string>
#include <vector>

namespace uvm {

std::vector<Instruction> parse_program(const std::string& text);

}
