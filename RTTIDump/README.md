# Dump runtime type information

[`RTTIDump`](src/main.cpp) is an F4SE plugin for inspecting the types and virtual tables of a running game.
It writes headers for that runtime. The library's checked-in headers combine multiple runtimes, so compare the
output with them before porting individual entries.

## Build and run

Use the [library build environment](../CONTRIBUTING.md#prerequisites) from the repository root. Use Release
for the scan. This example builds for VR. Replace `vr` with `flat` in both preset names for the flat build.

```powershell
cmake --preset build-release-msvc-vcpkg-vr
cmake --build --preset release-msvc-vcpkg-vr --target RTTIDump
```

Install `build/release-msvc-vcpkg-vr/RTTIDump/RTTIDump.dll` under `Data/F4SE/Plugins/` in a test profile
with the [matching runtime dependencies](../README.md#f4se-plugin-requirements). Check the
[plugin exports](src/main.cpp) before targeting a new game version. The current version declaration lists
`F4SE::RUNTIME_LATEST` (1.10.984) and omits the AE-specific flags.

## Find the output

Launch via F4SE. The plugin runs on `kGameDataReady`. It opens three relative paths in the game's working
directory and **overwrites existing files** with those names.

| File | Contents |
| --- | --- |
| `RTTI_IDs.h` | C++ type descriptors |
| `VTABLE_IDs.h` | Virtual tables for the types found |
| `NiRTTI_IDs.h` | NetImmerse runtime type information |

Flat builds emit `REL::ID` entries and VR emits `REL::Offset` entries. With a mod manager, check its
redirected output directory as well. If files are absent or empty, check the F4SE log for loader errors,
`rttidump.log` for scan failures and the working directory for write access.
