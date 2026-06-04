#include "nitrosim/scheduler.hpp"

#include <stdexcept>
#include <utility>

namespace nitrosim {

void VirtualGpuScheduler::add_vm(std::string vm_id, std::uint32_t weight) {
  if (weight == 0) {
    throw std::invalid_argument("weight must be greater than zero");
  }
  vms_.push_back({std::move(vm_id), weight, 0});
}

std::vector<std::string> VirtualGpuScheduler::schedule(std::uint32_t rounds) {
  std::vector<std::string> order;
  for (std::uint32_t round = 0; round < rounds; ++round) {
    for (auto& vm : vms_) {
      for (std::uint32_t i = 0; i < vm.weight; ++i) {
        ++vm.compute_quanta;
        order.push_back(vm.vm_id);
      }
    }
  }
  return order;
}

std::vector<VirtualGpu> VirtualGpuScheduler::vms() const {
  return vms_;
}

}  // namespace nitrosim
