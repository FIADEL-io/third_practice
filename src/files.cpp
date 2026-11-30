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

std::vector<uint8_t> read_binary(const std::string& path) {
  std::ifstream in(path, std::ios::binary);
  if (!in) {
    throw std::runtime_error("не удалось открыть " + path);
  }
  std::ostringstream buffer;
  buffer << in.rdbuf();
  const std::string& bytes = buffer.str();
  return std::vector<uint8_t>(bytes.begin(), bytes.end());
}

void write_dump(
    const std::string& path,
    const std::vector<int32_t>& data,
    int start,
    int end_inclusive) {
  if (start < 0 || end_inclusive < start ||
      end_inclusive >= static_cast<int>(data.size())) {
    throw std::runtime_error("неверный диапазон дампа");
  }
  std::ofstream out(path);
  if (!out) {
    throw std::runtime_error("не удалось записать " + path);
  }
  out << "address,value\n";
  for (int addr = start; addr <= end_inclusive; ++addr) {
    out << addr << "," << data[static_cast<size_t>(addr)] << "\n";
  }
}

}  // namespace uvm
