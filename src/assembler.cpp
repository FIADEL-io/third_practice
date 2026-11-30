#include "assembler.hpp"

#include <stdexcept>

namespace uvm {
namespace {

std::string strip_comment(const std::string& line) {
  std::string::size_type pos = line.find(';');
  if (pos == std::string::npos) {
    return line;
  }
  return line.substr(0, pos);
}

std::vector<std::string> tokenize(const std::string& text) {
  std::vector<std::string> words;
  std::string current;
  for (char ch : text) {
    bool split = ch == ' ' || ch == '\t' || ch == ',' || ch == '\r';
    if (split) {
      if (!current.empty()) {
        words.push_back(current);
        current.clear();
      }
    } else {
      current.push_back(ch);
    }
  }
  if (!current.empty()) {
    words.push_back(current);
  }
  return words;
}

std::runtime_error error_at(int line, const std::string& message) {
  return std::runtime_error(
      "строка " + std::to_string(line) + ": " + message);
}

int32_t parse_number(const std::string& token, int line) {
  if (token.empty()) {
    throw error_at(line, "пустое число");
  }
  std::size_t used = 0;
  long long value = 0;
  try {
    value = std::stoll(token, &used, 10);
  } catch (const std::exception&) {
    throw error_at(line, "не число: " + token);
  }
  if (used != token.size()) {
    throw error_at(line, "не число: " + token);
  }
  if (value < kConstMin || value > kConstMax) {
    throw error_at(line, "число вне диапазона константы");
  }
  return static_cast<int32_t>(value);
}

Instruction parse_line(const std::vector<std::string>& words, int line) {
  const std::string& name = words[0];
  if (name == "push") {
    if (words.size() != 2) {
      throw error_at(line, "push ждет одну константу");
    }
    return Instruction{Op::Push, parse_number(words[1], line)};
  }
  if (name == "load") {
    if (words.size() != 1) {
      throw error_at(line, "у load нет аргументов");
    }
    return Instruction{Op::Load, 0};
  }
  if (name == "store" || name == "sgn") {
    if (words.size() != 2) {
      throw error_at(line, name + " ждет смещение");
    }
    int32_t offset = parse_number(words[1], line);
    if (offset < 0 || static_cast<uint32_t>(offset) > kOffsetMask) {
      throw error_at(line, "смещение должно быть от 0 до 1023");
    }
    Op op = name == "store" ? Op::Store : Op::Sgn;
    return Instruction{op, offset};
  }
  throw error_at(line, "неизвестная команда: " + name);
}

}  // namespace

std::vector<Instruction> parse_program(const std::string& text) {
  std::vector<Instruction> program;
  int line_no = 1;
  std::string line;
  for (size_t i = 0; i <= text.size(); ++i) {
    bool at_end = i == text.size();
    char ch = at_end ? '\n' : text[i];
    if (ch != '\n') {
      line.push_back(ch);
      continue;
    }
    std::vector<std::string> words = tokenize(strip_comment(line));
    if (!words.empty()) {
      program.push_back(parse_line(words, line_no));
    }
    line.clear();
    ++line_no;
  }
  return program;
}

}  // namespace uvm
