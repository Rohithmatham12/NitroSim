#pragma once

#include <cstdint>
#include <map>
#include <string>

namespace nitrosim {

class MmioRegion {
 public:
  explicit MmioRegion(std::uint64_t base, std::uint64_t size);

  void define_register(std::uint64_t offset, std::string name, std::uint32_t reset_value = 0);
  void write(std::uint64_t guest_address, std::uint32_t value);
  std::uint32_t read(std::uint64_t guest_address) const;
  std::string register_name(std::uint64_t guest_address) const;

 private:
  struct Register {
    std::string name;
    std::uint32_t value;
  };

  std::uint64_t base_;
  std::uint64_t size_;
  std::map<std::uint64_t, Register> registers_;

  std::uint64_t offset_for(std::uint64_t guest_address) const;
};

}  // namespace nitrosim
