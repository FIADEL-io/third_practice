#pragma once

#include <string>

namespace uvm {

std::string read_text(const std::string& path);
void write_text(const std::string& path, const std::string& text);

}
