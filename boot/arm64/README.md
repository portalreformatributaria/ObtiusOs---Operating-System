# ARM64 Boot Scaffolding

`start.S` is a placeholder symbol only. It returns immediately and does not
establish an execution environment, initialize hardware, or transfer control
to a kernel entry point.

A real startup implementation depends on selecting and documenting a device
boot protocol. No phone boot flow or Snapdragon compatibility is implemented.
