#include "test_helpers.hpp"

#include "nitrosim/vfio.hpp"

TEST_CASE(vfio_blocks_unisolated_passthrough) {
  nitrosim::VfioManager manager;
  manager.add_device({"gpu0", 3});
  REQUIRE(!manager.bind_to_vm("gpu0", "vm-a"));
}

TEST_CASE(vfio_binds_isolated_device_to_vm) {
  nitrosim::VfioManager manager;
  manager.add_device({"gpu0", 3});
  manager.isolate_group(3);
  REQUIRE(manager.bind_to_vm("gpu0", "vm-a"));
  REQUIRE(manager.device("gpu0").vm_id.value() == "vm-a");
}
