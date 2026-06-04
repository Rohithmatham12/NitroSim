#include <iostream>

#include "nitrosim/interrupt.hpp"
#include "nitrosim/mmio.hpp"
#include "nitrosim/scheduler.hpp"
#include "nitrosim/vfio.hpp"

int main() {
  nitrosim::VfioManager vfio;
  vfio.add_device({"gpu0", 7});
  vfio.isolate_group(7);
  std::cout << "bind gpu0 -> vm-a: " << (vfio.bind_to_vm("gpu0", "vm-a") ? "ok" : "blocked") << "\n";

  nitrosim::MmioRegion mmio(0x80000000, 0x1000);
  mmio.define_register(0x10, "COMMAND");
  mmio.write(0x80000010, 0x1);
  std::cout << "mmio COMMAND=" << mmio.read(0x80000010) << "\n";

  nitrosim::InterruptRouter interrupts;
  interrupts.route("gpu0", "vm-a", 32);
  interrupts.raise("gpu0", 32);
  std::cout << "interrupts=" << interrupts.drain("vm-a").size() << "\n";

  nitrosim::VirtualGpuScheduler scheduler;
  scheduler.add_vm("vm-a", 2);
  scheduler.add_vm("vm-b", 1);
  std::cout << "schedule slots=" << scheduler.schedule(3).size() << "\n";
  return 0;
}
