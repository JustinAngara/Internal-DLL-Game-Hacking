# Cerberus — anti-cheat-side kernel driver

Kernel-mode (KMDF) driver for the **anti-cheat** side of the project (the
`Argus-AntiCheat` family).

Self-contained: it has its own `cmake/FindWDK`, `build.cmd`, source and IOCTL
header, so it can be lifted into its own repo (`Cerberus-AntiCheatDriver`) during
the migration without touching anything else.

## Build
Standalone — **not** part of the main usermode CMake build. From this folder:

```
build.cmd            # Release by default
build.cmd Debug
```

Produces `Cerberus.sys` (+ `CerberusTest.exe`). Set `-DSIGN_CERT_NAME=...` to
test-sign.

> Note: `src/driver.c` and `include/procdriver_ioctl.h` are currently a straight
> copy of the original single driver and are **identical** to Erebus's. Diverge
> them as the cheat/anti-cheat drivers grow apart.
