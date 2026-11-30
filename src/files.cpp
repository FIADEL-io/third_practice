#include "files.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace uvm {

std::string read_text(const std::string& path) {
  std::ifstream in(path, std::ios::binary);
  if (!in) {
    throw std::runtime_error("не удалось открыть " + path);
  }
  std::ostringstream buffer;
  buffer << in.rdbuf();
  return buffer.str();
}

void write_text(const std::string& path, const std::string& text) {
  std::ofstream out(path, std::ios::binary);
  if (!out) {
    throw std::runtime_error("не удалось записать " + path);
  }
  out << text;
  if (!out) {
    throw std::runtime_error("ошибка записи " + path);
  }
}

void write_binary(const std::string& path, const std::vector<uint8_t>& data) {
  std::ofstream out(path, std::ios::binary);
  if (!out) {
    throw std::runtime_error("не удалось записать " + path);
  }
  if (data.empty()) {
    return;
  }
  out.write(
      reinterpret_cast<const char*>(data.data()),
      static_cast<std::streamsize>(data.size()));
  if (!out) {
    throw std::runtime_error("ошибка записи " + path);
  }
}

}  // namespace uvm
