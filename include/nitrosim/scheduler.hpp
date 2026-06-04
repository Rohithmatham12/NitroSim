#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace nitrosim {

struct VirtualGpu {
  std::string vm_id;
  std::uint32_t weight{1};
  std::uint64_t compute_quanta{0};
};

class VirtualGpuScheduler {
 public:
  void add_vm(std::string vm_id, std::uint32_t weight);
  std::vector<std::string> schedule(std::uint32_t rounds);
  std::vector<VirtualGpu> vms() const;

 private:
  std::vector<VirtualGpu> vms_;
};

}  // namespace nitrosim
