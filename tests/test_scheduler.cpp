#include "test_helpers.hpp"

#include "nitrosim/scheduler.hpp"

TEST_CASE(vgpu_scheduler_allocates_weighted_compute_slots) {
  nitrosim::VirtualGpuScheduler scheduler;
  scheduler.add_vm("vm-a", 2);
  scheduler.add_vm("vm-b", 1);
  const auto order = scheduler.schedule(4);
  const auto vms = scheduler.vms();

  REQUIRE(order.size() == 12);
  REQUIRE(vms[0].compute_quanta == 8);
  REQUIRE(vms[1].compute_quanta == 4);
}
