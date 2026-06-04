#include "test_helpers.hpp"

#include "nitrosim/interrupt.hpp"

TEST_CASE(interrupt_router_delivers_to_vm_queue) {
  nitrosim::InterruptRouter router;
  router.route("gpu0", "vm-a", 44);
  router.raise("gpu0", 44);
  auto interrupts = router.drain("vm-a");

  REQUIRE(interrupts.size() == 1);
  REQUIRE(interrupts[0].device_id == "gpu0");
  REQUIRE(interrupts[0].vector == 44);
}
