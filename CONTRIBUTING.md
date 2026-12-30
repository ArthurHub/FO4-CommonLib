# Contributing to FO4-CommonLib

For a plugin that consumes the library, follow [Getting started](CommonLibF4/docs/getting-started.md).
For changes to the library itself, run the commands below from the repository root.

## Prerequisites

- Visual Studio 2022 or 2026 with the C++ desktop workload and C++23 support
- [CMake](https://cmake.org/) 3.21 or newer and [Ninja](https://ninja-build.org/)
- [vcpkg](https://github.com/microsoft/vcpkg) with `VCPKG_INSTALLATION_ROOT` pointing to the checkout.
  The presets use [vcpkg.json](vcpkg.json) to install dependencies, including Catch2.
- Python 3 and [pre-commit](https://pre-commit.com/). Run `pre-commit install` once after cloning.

## Build and test

Use an x64 Developer PowerShell. This runs the cross build with all four simulated runtimes.

```powershell
cmake --preset build-debug-msvc-vcpkg-all
cmake --build --preset debug-msvc-vcpkg-all
ctest --preset all
```

Repeat with `vr` or `flat` in place of `all` in all three commands for each layout your change affects.
The cross build can exclude members that only exist in a single-runtime layout.
See [runtime support](CommonLibF4/docs/runtime-support.md).

- Put Catch2 tests under [CommonLibF4/tests](CommonLibF4/tests), mirroring the header path and using
  `*Tests.cpp` names. CTest runs each case once per enabled runtime.
- [NoGame.cpp](CommonLibF4/tests/NoGame.cpp) enables `REL::NO_GAME`. Avoid engine calls and allocations from
  the game heap, including strings interned by the game and containers that grow using its allocator.
- Use [`Tests::forGame` and `Tests::offsetOf`](CommonLibF4/tests/Runtimes.h) for version-specific values and
  accessor offsets. Derive expected offsets independently of the implementation. The argument order for
  `forGame` is **1.10.163, 1.10.984, 1.11.240, VR**. VR comes third in `RelocationID`.

After adding, removing or renaming a header, source or test, run `python CommonLibF4/scripts/glob_files.py`.
Review and include the resulting changes to `RE/Fallout.h`, `F4SE/F4SE.h`, `cmake/sourcelist.cmake` and
`cmake/testlist.cmake` under `CommonLibF4/`.

## Add or change a binding

1. Check the signature, layout and address for each supported runtime. Use zero for a missing address.
   [Runtime support](CommonLibF4/docs/runtime-support.md#missing-addresses) explains ID and offset arguments.
2. Record [VR evidence](VRAddressCheck/README.md#vr-markers) on the relocation line. If the name, arguments,
   result or description of a verified binding changes, return it to `tested` pending independent review.
3. For an address change, run [VRAddressCheck](VRAddressCheck/README.md). Check that any added VR ID exists
   in the minimum release declared in [IDDB.h](CommonLibF4/include/REL/IDDB.h).
   [AEAddressMatch](AEAddressMatch/README.md) helps identify 1.11.x IDs.
4. For a hook or patch, add one declaration covering all runtimes to
   [HookSites.h](CommonLibF4/include/RE/Bethesda/HookSites.h). Record the original callee or expected bytes.
5. Use [FO4-RE-Bench](README.md#fo4-re-bench) for behavior that needs a running game. Record the observable
   effect and the version tested. A successful return alone does not establish the effect.

## Before submitting

- Run `pre-commit run --files <changed files>` with the paths you changed. Review any edits and rerun until it passes.
- Document breaking changes in [CHANGELOG.md](CHANGELOG.md) alongside the code. Give the old name, replacement
  and migration steps. Call out changes that still compile but behave differently.
- Use a type-prefixed title such as `fix: correct the VR camera offset`. Include the builds and runtime checks
  you ran, and identify any runtime you could not verify.
