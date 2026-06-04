#include "test_helpers.hpp"

#include "nitrosim/mmio.hpp"

TEST_CASE(mmio_maps_guest_register_access) {
  nitrosim::MmioRegion region(0x1000, 0x100);
  region.define_register(0x20, "DOORBELL");
  region.write(0x1020, 0xCAFE);

  REQUIRE(region.read(0x1020) == 0xCAFE);
  REQUIRE(region.register_name(0x1020) == "DOORBELL");
}
