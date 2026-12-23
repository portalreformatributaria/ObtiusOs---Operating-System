# ARM64 Boot Scaffolding

`start.S` is a placeholder symbol only. It returns immediately and does not
establish an execution environment, initialize hardware, or transfer control
to a kernel entry point.

## Internal Assembly-to-C contract

`obti_kernel_entry(const struct obti_boot_info *)` is the intended C boundary.
If a future AArch64 startup caller invokes it, the pointer is passed in `x0`
under AAPCS64 and the status result is returned in `w0`. The version 1 record
contains its version and size, reserved flags, and an optional array of
physical memory regions (usable or reserved). The record and its region array
must remain readable for the duration of the call and be naturally aligned for
their C types. A zero region count requires a null array pointer; a nonzero
count requires a nonnull pointer. A future caller must also provide a valid
AAPCS64 stack aligned to 16 bytes; the current entry does not establish one.

The kernel currently validates the record and region descriptors only. Valid
input returns `OBTI_STATUS_NOT_IMPLEMENTED`, because no kernel services are
started yet. It does not consume the memory map, initialize a stack or MMU,
configure exceptions or interrupts, or start hardware services. Unknown
trailing fields are permitted when `struct_size` is at least the version 1
structure size; version 1 reserved flags and per-region reserved fields must
be zero.

This is only an internal C ABI, not a bootloader protocol. `start.S` does not
call the C entry, and no external source for the boot record, initial exception
level, MMU state, interrupt mask state, or usable stack has been selected.
Implementing a real handoff requires documenting those prerequisites and a
device boot protocol first. No phone boot flow or Snapdragon compatibility is
implemented.
