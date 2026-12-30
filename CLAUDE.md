# CLAUDE.md

FO4-CommonLib is a fork of [alandtse/CommonLibF4](https://github.com/alandtse/CommonLibF4) (the `upstream` remote):
the game's reverse-engineered types and addresses and the F4SE glue, for plugins of Fallout 4 VR 1.2.72 and flat
Fallout 4 1.10.163, 1.10.984 and 1.11.240. [FO4-CommonFramework](https://github.com/ArthurHub/FO4-CommonFramework)
carries it as a submodule, and the mods build on that. It keeps upstream's names: the CMake target
`CommonLibF4::CommonLibF4` and the namespaces `RE`, `REL` and `F4SE`. The [README](README.md) has the builds, the
`// VR:` markers and the tools.

## Build

- The `ENABLE_FALLOUT_*` options pick the runtimes. The framework builds VR alone or flat alone, devbench the cross
  build (`FALLOUT_CROSS_VR`). Build a change in each build whose code it touches: the presets are
  `build-debug-msvc-vcpkg-vr` / `-flat` / `-all` (configure) and `debug-msvc-vcpkg-vr` / `-flat` / `-all` (build).
- A new or removed file: run `python CommonLibF4/scripts/glob_files.py`, which writes `RE/Fallout.h`, `F4SE/F4SE.h`,
  `cmake/sourcelist.cmake` and `cmake/testlist.cmake`. CI fails on a stale one.
- Unit tests (Catch2) are in `CommonLibF4/tests/`, in the folders of `include/`, named `*Tests.cpp`. The presets build
  them (`BUILD_TESTS`); run them with `ctest --preset vr` / `flat` / `all`. `tests/NoGame.cpp` sets `REL::NO_GAME`: a
  test may use whatever doesn't read or call the game, so no heap (`malloc`, `BSFixedString`, a `BSTArray`
  that grows without an allocator of the test's own).
- ctest runs the suite once as each game version of the build (`1.11.240/BSTimer: ...`), which it names in the environment
  variable `COMMONLIB_NO_GAME_VERSION`; started by hand without it, the tests run as VR, or as 1.10.163 in a flat build. A
  value that differs between the games is checked with `Tests::forGame` (`tests/Runtimes.h`), and an accessor's offset
  with `Tests::offsetOf`: a new or changed one gets its line, with offsets read off the exes, not off the accessor.
- `pre-commit run --files <changed files>` formats (clang-format 16, tabs) and runs the checks.

## Addresses

- `REL::RelocationID(f4, ng[, vr[, ae]])`: `f4` is the 1.10.163 ID, `ng` the 1.10.984 one, `vr` the VR address
  library's (the `f4` ID when left out, as the VR library keeps old-gen IDs), `ae` the 1.11.x one (the `ng` ID when
  left out; `AEAddressMatch` finds where 1.11.x moved it). An address with no VR ID is a `REL::VariantID(f4, ng,
  vrOffset)`.
- Use an explicit zero for an unsupported runtime in `RelocationID` or `VariantID`. Guard optional bindings with
  `address()` before use. Using a zero-address relocation terminates the process, as does a write in the first 64 KiB.
  A nonzero ID absent from the database terminates the process during lookup, before the guard can run.
  See [missing addresses](CommonLibF4/docs/runtime-support.md#missing-addresses).
- Every relocation's line carries its `// VR:` marker, set in the change that adds or tests it: `checked` (read in the exe,
  never seen to work), `tested` (a test saw its effect in the game, or a released mod uses it; a call that only ran or gave a
  plausible answer stays `checked`), `verified` (tested, and a blind reading of the code agrees with name, arguments, result
  and comment) or `broken (why)`. A change of any of those four makes a `verified` one `tested`. More in
  [VRAddressCheck](VRAddressCheck/README.md). Run VRAddressCheck before
  committing a change to an address: exit 1 is a failure. An ID has to be in the VR address library release
  `IDDB::MINIMUM_VR_ADDRESS_LIBRARY` names, which `F4SE::Init` requires of the player.
- A place mods hook or patch goes in `RE/Bethesda/HookSites.h`, one declaration for all runtimes: a `CallSite` has the
  function, the offset into it and the callee, a `PatchSite` the function, the offset and the bytes the unpatched game has
  there (a runtime without the site has function ID 0). `VRHookSites.h` and `FlatHookSites.h` only keep the names some
  sites had there: nothing new goes in. A VR-only engine piece with no ID goes in `RE/Bethesda/VR*.h`.

## Layouts

- A field at a different offset on flat and VR is read through an accessor that switches at runtime:
  `REL::RelocateMember<T>(this, flatOffset, vrOffset)` or the type's `GetRuntimeData()`. A member under
  `#ifdef ENABLE_FALLOUT_VR` is right in a VR-only build alone, since the cross build lays each type out as one game
  (`PlayerCharacter` as VR, `ActorState`'s bits as flat).
- A VR-only member that would break the cross build's layout is under
  `#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)`.
- VR's vtables shift from some slot on (`NiObject`'s by 2, `NiAVObject`'s and `NiNode`'s by 3): a NetImmerse or
  Havok virtual is a non-virtual wrapper, `REL::RelocateVirtual<Fn>(flatSlot, vrSlot, this, ...)`, each slot read off
  its game.

## Commits and versions

- Work is on `master`. A breaking change goes into [CHANGELOG.md](CHANGELOG.md) in the same commit: the old name, the new one and
  what a plugin has to do, and first of all when the old code still compiles and means something else.
- Conventional Commits, as the PR title lint checks. A change that only tags relocations tested is
  `chore: <what> tested on VR`.
- The version is in three places that move together: `project(... VERSION)` in `CommonLibF4/CMakeLists.txt`,
  `version-semver` in `vcpkg.json` and `version-string` in `CommonLibF4/vcpkg.json`. Every linking binary embeds it in
  its license notice. With a new version refresh the README's Numbers: FO4-RE-Bench's
  `py -3.13 tools/LibraryStats/library_stats.py --since <the last version's tag>` prints them. Count pass, fail and
  skip outcomes from a committed bench snapshot and pin the release links to that commit. Leave the latest results link on main.
