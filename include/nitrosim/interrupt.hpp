#pragma once

#include <cstdint>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

namespace nitrosim {

struct Interrupt {
  std::string vm_id;
  std::string device_id;
  std::uint32_t vector{0};
};

class InterruptRouter {
 public:
  void route(std::string device_id, std::string vm_id, std::uint32_t vector);
  void raise(const std::string& device_id, std::uint32_t vector);
  std::vector<Interrupt> drain(const std::string& vm_id);

 private:
  std::unordered_map<std::string, std::string> routes_;
  std::unordered_map<std::string, std::queue<Interrupt>> queues_;
};

}  // namespace nitrosim
