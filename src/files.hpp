#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace uvm {

std::string read_text(const std::string& path);
std::vector<uint8_t> read_binary(const std::string& path);
void write_text(const std::string& path, const std::string& text);
void write_binary(const std::string& path, const std::vector<uint8_t>& data);
void write_dump(
    const std::string& path,
    const std::vector<int32_t>& data,
    int start,
    int end_inclusive);

}
