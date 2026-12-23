# Development Roadmap

This roadmap describes work to be done, not existing capabilities. Milestones
should be considered complete only when their outputs are implemented and
verified.

## 1. Establish build and design foundations

- Select and document the initial development board and boot protocol.
- Define the kernel entry contract, memory layout, and toolchain.
- Keep host-side source checks and AArch64 object compilation reproducible.

## 2. Implement minimal kernel foundations

- Add a real AArch64 entry path and a documented handoff to ObtiKernel.
- Establish the initial C entry/initialization boundary and public header
  structure; these declarations do not yet implement kernel services.
- Define kernel interfaces and implement the first verified kernel
  mechanisms.
- Document which components run in kernel space and which are isolated,
  validating the chosen hybrid design.

## 3. Add hardware support

- Establish board support and implement drivers based on verified hardware
  documentation.
- Validate each component on selected hardware before claiming support.
- Treat the Snapdragon 8 Elite Gen 6 as a planned target until hardware
  details, drivers, and boot support are implemented and tested.

## 4. Build system and user interface components

- Define system services and stable interfaces before adding applications.
- Implement ObtiUI with the planned minimal white-and-gray design and light
  and dark modes.
- Implement ObtiTerminal after the required system interfaces are available.

## 5. Validate complete device boot

- Integrate startup, kernel, drivers, system components, and interface into
  a documented device build.
- Test boot and core behavior on supported hardware.
- Claim phone bootability or device compatibility only after repeatable
  hardware validation.
