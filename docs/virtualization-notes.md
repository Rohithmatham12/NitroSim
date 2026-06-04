# GPU Virtualization Notes

## VFIO-Inspired Passthrough

VFIO exposes a device to a guest while relying on IOMMU isolation so the device cannot DMA into memory outside the assigned domain. NitroSim models this with isolation groups: a device can be bound to a VM only when its group is marked isolated.

## MMIO Emulation

Guest drivers interact with devices through memory-mapped register offsets. NitroSim maps offsets to host-side register values and validates that reads/writes stay inside the registered MMIO region.

## Interrupt Routing

Device events become interrupts routed to a VM. NitroSim records those events in a per-VM queue, modeling the high-level shape of MSI/MSI-X style delivery without emulating real APIC details.

## SR-IOV, MIG, and vGPU

- SR-IOV partitions one physical device into virtual functions.
- MIG partitions GPU compute and memory resources into hardware-isolated instances.
- vGPU presents time-sliced or partitioned GPU resources to guest VMs.

NitroSim's scheduler models the vGPU side by assigning compute slices across VMs according to requested weights.
