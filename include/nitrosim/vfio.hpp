#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace nitrosim {

struct Device {
  std::string id;
  std::uint32_t isolation_group{0};
  bool bound_to_host{true};
  std::optional<std::string> vm_id;
};

class VfioManager {
 public:
  void add_device(Device device);
  void isolate_group(std::uint32_t group);
  bool bind_to_vm(const std::string& device_id, const std::string& vm_id);
  bool release_to_host(const std::string& device_id);
  Device device(const std::string& device_id) const;
  std::vector<Device> devices() const;

 private:
  std::unordered_map<std::string, Device> devices_;
  std::vector<std::uint32_t> isolated_groups_;
};

}  // namespace nitrosim
