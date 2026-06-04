#include "nitrosim/vfio.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace nitrosim {

void VfioManager::add_device(Device device) {
  devices_[device.id] = std::move(device);
}

void VfioManager::isolate_group(std::uint32_t group) {
  if (std::find(isolated_groups_.begin(), isolated_groups_.end(), group) == isolated_groups_.end()) {
    isolated_groups_.push_back(group);
  }
}

bool VfioManager::bind_to_vm(const std::string& device_id, const std::string& vm_id) {
  auto& dev = devices_.at(device_id);
  const bool isolated = std::find(isolated_groups_.begin(), isolated_groups_.end(), dev.isolation_group) != isolated_groups_.end();
  if (!isolated || !dev.bound_to_host) {
    return false;
  }
  dev.bound_to_host = false;
  dev.vm_id = vm_id;
  return true;
}

bool VfioManager::release_to_host(const std::string& device_id) {
  auto& dev = devices_.at(device_id);
  dev.bound_to_host = true;
  dev.vm_id.reset();
  return true;
}

Device VfioManager::device(const std::string& device_id) const {
  return devices_.at(device_id);
}

std::vector<Device> VfioManager::devices() const {
  std::vector<Device> out;
  for (const auto& pair : devices_) {
    out.push_back(pair.second);
  }
  return out;
}

}  // namespace nitrosim
