# NitroSim

NitroSim is a C++17/Python simulator for GPU virtualization and hypervisor concepts. It models a simplified VFIO-inspired device passthrough flow, memory-mapped I/O register access, interrupt routing, and virtual GPU scheduling across VM instances.

The project does not emulate real KVM/QEMU or AWS Nitro internals. It is a learning simulator that makes the architecture concepts concrete and testable.

## Quick Start

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/nitrosim_cli
python3 python/topology_report.py
```

## What It Demonstrates

- VFIO-inspired isolation groups and passthrough binding.
- MMIO register mapping and guest-to-host register access.
- Interrupt routing from virtual devices to VM interrupt queues.
- vGPU scheduler that arbitrates compute slices across VMs.
- SR-IOV, MIG, vGPU, KVM/QEMU, and VFIO study notes.

## Interview Talking Points

- `src/vfio.cpp`: how isolation groups protect devices before passthrough.
- `src/mmio.cpp`: how register offsets map guest accesses to device state.
- `src/interrupt.cpp`: how device events are routed to VM-visible interrupts.
- `src/scheduler.cpp`: how fair scheduling partitions simulated GPU time.
