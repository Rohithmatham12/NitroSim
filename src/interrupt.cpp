#include "nitrosim/interrupt.hpp"

#include <stdexcept>
#include <utility>

namespace nitrosim {

void InterruptRouter::route(std::string device_id, std::string vm_id, std::uint32_t vector) {
  routes_[device_id + ":" + std::to_string(vector)] = std::move(vm_id);
}

void InterruptRouter::raise(const std::string& device_id, std::uint32_t vector) {
  const auto key = device_id + ":" + std::to_string(vector);
  const auto found = routes_.find(key);
  if (found == routes_.end()) {
    throw std::runtime_error("interrupt route not found");
  }
  queues_[found->second].push({found->second, device_id, vector});
}

std::vector<Interrupt> InterruptRouter::drain(const std::string& vm_id) {
  std::vector<Interrupt> out;
  auto& queue = queues_[vm_id];
  while (!queue.empty()) {
    out.push_back(queue.front());
    queue.pop();
  }
  return out;
}

}  // namespace nitrosim
