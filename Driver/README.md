# Driver — kernel-mode components

This folder was a single generic KMDF driver (`ProcDriver`). It is now split into
the two kernel drivers the project actually needs, one per side. Each is a
**self-contained, independently-buildable** copy (its own `cmake/FindWDK`,
`build.cmd`, source and IOCTL header) so it can later become its own repo without
further surgery.

| Folder                     | Driver                 | Side       | Future repo                |
| -------------------------- | ---------------------- | ---------- | -------------------------- |
| `Erebus-CheatDriver/`      | `Erebus.sys`           | cheat      | `Erebus-CheatDriver`       |
| `Cerberus-AntiCheatDriver/`| `Cerberus.sys`         | anti-cheat | `Cerberus-AntiCheatDriver` |

Neither is part of the main usermode CMake build — build each from its own folder
with `build.cmd` (see its README).

## Status
This is the minimal physical split only. Both drivers are currently **identical
copies** of the original (`src/driver.c`, `include/procdriver_ioctl.h`); only the
CMake project/target names differ (so they produce distinct `.sys`/test binaries).
Diverge their sources as the cheat and anti-cheat drivers take on their own jobs.
