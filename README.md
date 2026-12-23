# ObtiusOS

ObtiusOS is an independent mobile operating system project under development.
Its planned kernel, **ObtiKernel**, targets ARM64/AArch64 and is intended to
use a hybrid kernel architecture. The primary implementation language is C,
with assembly reserved for low-level startup work.

The planned user interface is **ObtiUI**, with a minimal white-and-gray
visual design and light and dark modes. **ObtiTerminal** is the planned
terminal environment. These are project goals, not features currently
implemented in this repository.

The long-term target is the Snapdragon 8 Elite Gen 6, but no support,
drivers, or device compatibility have been implemented or verified. The
current ARM64 startup source is a placeholder and does not call the initial
C kernel entry. The C entry and initialization boundary are scaffolding;
they do not initialize hardware or make this repository bootable.

**Developer:** Deivid

## Repository layout

- `boot/` — ARM64 startup scaffolding.
- `kernel/` — ObtiKernel source and public headers.
- `drivers/` — reserved for future device drivers.
- `interface/` — reserved for the planned ObtiUI.
- `terminal/` — reserved for the planned ObtiTerminal.
- `system/` — reserved for future system services and components.
- `apps/` — reserved for native applications.
- `tools/` — development and build tools.
- `docs/` — architecture notes and development roadmap.

## Build checks

Run `make check-c` to syntax-check the kernel C sources with a host C
compiler. Run `make` to compile the kernel C objects and ARM64 assembly
object separately with an AArch64 cross compiler (by default,
`aarch64-linux-gnu-gcc`). Set `CROSS_COMPILE` to use a different toolchain
prefix.

The interrupt and memory headers declare future interfaces only; no
implementations are linked. These checks do not link a kernel image or
demonstrate that ObtiusOS can boot on a phone. See
[the architecture document](docs/ARCHITECTURE.md) and
[the roadmap](docs/ROADMAP.md) for current scope and planned work.
