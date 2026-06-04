#include "nitrosim/mmio.hpp"

#include <stdexcept>
#include <utility>

namespace nitrosim {

MmioRegion::MmioRegion(std::uint64_t base, std::uint64_t size) : base_(base), size_(size) {}

void MmioRegion::define_register(std::uint64_t offset, std::string name, std::uint32_t reset_value) {
  if (offset >= size_) {
    throw std::out_of_range("register offset outside MMIO region");
  }
  registers_[offset] = {std::move(name), reset_value};
}

void MmioRegion::write(std::uint64_t guest_address, std::uint32_t value) {
  registers_.at(offset_for(guest_address)).value = value;
}

std::uint32_t MmioRegion::read(std::uint64_t guest_address) const {
  return registers_.at(offset_for(guest_address)).value;
}

std::string MmioRegion::register_name(std::uint64_t guest_address) const {
  return registers_.at(offset_for(guest_address)).name;
}

std::uint64_t MmioRegion::offset_for(std::uint64_t guest_address) const {
  if (guest_address < base_ || guest_address >= base_ + size_) {
    throw std::out_of_range("guest address outside MMIO region");
  }
  return guest_address - base_;
}

}  // namespace nitrosim
