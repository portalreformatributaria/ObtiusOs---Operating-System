# ObtiusOS Architecture

## Project direction

ObtiusOS is intended to be an independent mobile operating system. The
planned kernel is **ObtiKernel**, with a hybrid kernel architecture and an
ARM64/AArch64 processor target. C is the primary implementation language;
assembly is reserved for low-level startup.

The planned graphical interface is **ObtiUI**. Its visual direction is
minimalist, using white and gray with light and dark modes. **ObtiTerminal**
is the planned terminal environment. These are goals and do not describe
implemented features.

## Planned hardware target

The Snapdragon 8 Elite Gen 6 is a planned target only. The repository
contains no device drivers, board support package, verified hardware
compatibility, or device-specific boot protocol. No compatibility claim is
made.

## Current repository state

- `boot/arm64/start.S` exports a placeholder that returns immediately. It
  does not initialize a device or start a kernel.
- `kernel/entry.c` defines an internal AAPCS64 C entry accepting a versioned
  boot-info pointer in `x0`. `kernel/kernel.c` validates its version, size,
  reserved fields, and memory-region descriptors. The boot placeholder does
  not call this entry, and validation does not initialize hardware or memory.
- `kernel/include/obtius/` contains public C and ARM64 type definitions.
  The interrupt and memory headers declare future interfaces only; they
  have no implementations or linked behavior.
- `drivers/`, `interface/`, `terminal/`, `system/`, `apps/`, and `tools/`
  are reserved areas, not implemented subsystems.
- The Makefile can compile source objects with an AArch64 cross compiler.
  Object compilation does not link a kernel image or make the OS bootable.

The ARM64 types describe fixed-width integer representations for the
architecture target. The boot-info structure defines an internal C handoff
contract, not a device memory map source or bootloader protocol. Physical
address width, interrupt controller, initial exception level, MMU state,
interrupt mask state, and startup stack are not defined.

## Intended separation

The target architecture is a hybrid kernel: kernel-resident mechanisms and
services will coexist with isolated system components where appropriate.
The specific boundaries, IPC model, memory model, and privilege transitions
remain undecided and require design and implementation before they can be
considered architecture facts.

Startup must eventually follow a selected device boot protocol and establish
the processor state, memory map, and handoff contract required by ObtiKernel.
Those requirements are not defined by the current placeholder.
