# FO4-CommonLib

A C++23 library for building F4SE plugins for Fallout 4 VR and flat Fallout 4. Read game objects, call engine functions,
listen for events and check hook sites across four runtimes. [VR verification tags](#what-works-on-vr) distinguish
bindings checked in the executable from those tested in the game.

**[Build your first plugin](CommonLibF4/docs/getting-started.md)** ·
**[Find an API](CommonLibF4/docs/api-overview.md)** ·
**[Upgrade to 3.0.0](CHANGELOG.md#before-you-update)**

This fork of [alandtse/CommonLibF4](https://github.com/alandtse/CommonLibF4) maintains VR and pre-NG support
alongside newer flat releases. It retains the CMake target `CommonLibF4::CommonLibF4` and the `RE`, `REL` and
`F4SE` namespaces. For a mod template with configuration and packaging, see
[FO4-CommonFramework](https://github.com/ArthurHub/FO4-CommonFramework).

## Builds

| Choose | Game versions | When to use it |
| --- | --- | --- |
| VR | 1.2.72 | Your plugin uses VR layouts or VR-only members |
| Flat | 1.10.163, 1.10.984, 1.11.240 | One DLL for the three flat releases |
| Cross (default) | VR and flat | One DLL for both. Many classes have [the wrong member offsets](CommonLibF4/docs/runtime-support.md#classes-that-differ-in-a-cross-build) on one of the two games, so your code needs runtime accessors |

For example, `NiCamera::viewFrustum` is a pointer in VR and an inline value on flat. Use `GetViewFrustum()` in
shared code. See [runtime support](CommonLibF4/docs/runtime-support.md) for CMake options, version checks and
missing addresses. Only 1.11.240 has been checked in the 1.11.x series.

## Guides

| I want to… | Start here |
| --- | --- |
| Fix a plugin that fails to load | [Runtime files and troubleshooting](CommonLibF4/docs/getting-started.md#troubleshooting) |
| Share one codebase across VR and flat | [Runtime support](CommonLibF4/docs/runtime-support.md) |
| React to game loads and menu changes | [Messages and events](CommonLibF4/docs/events.md) |
| Know which thread my code runs on | [Threads](CommonLibF4/docs/threads.md) |
| Find a reference, count items or inspect equipped stacks | [Actors and inventory](CommonLibF4/docs/actors-and-inventory.md) |
| Hook a call, or run code every frame | [Hooks and patches](CommonLibF4/docs/hooks.md) |
| Cast a ray, create a body or handle collisions | [Havok](CommonLibF4/docs/havok.md) |
| Change lights or work with the Pip-Boy and per-eye cameras | [VR layouts and rendering](CommonLibF4/docs/vr-lights-pipboy-camera.md) |
| Check binding coverage and in-game results | [Coverage](#numbers) and [test results](#in-game-test-results) |
| Add a binding or test the library | [Contributing](CONTRIBUTING.md), [build commands](#build-and-test-the-library) and [tools](#tools) |

Upgrading from 2.0.0? Check [changes that still compile](CHANGELOG.md#compiles-as-before-does-something-else)
even if your build passes.

## F4SE Plugin Requirements

Players need the script extender and address database for their game version.

| Game | Script extender | Address database |
| --- | --- | --- |
| VR | [F4SEVR](https://f4se.silverlock.org/) | [VR Address Library for F4SEVR Plugins](https://www.nexusmods.com/fallout4/mods/64879) **1.14.0 or newer** |
| Flat | [F4SE](https://f4se.silverlock.org/) | [Address Library for F4SE Plugins](https://www.nexusmods.com/fallout4/mods/47327) |

`F4SE::Init` checks the VR Address Library minimum at startup. Include it in your mod's requirements.
Before publishing a DLL, read the [license and source requirements](#license).

## What works on VR

Look for a comment on the line that declares the relocation.

| Tag | Evidence on VR |
| --- | --- |
| `// VR: verified` | Tested in game. An independent reading of the executable also confirms the name, arguments, result and description |
| `// VR: tested` | A test observed the effect in game, or a mod that is known to work relies on it. Use by a mod alone is not enough. Details in the description may still be wrong |
| `// VR: checked` | The address and arguments were checked in the executable. The effect still needs confirmation in game |
| `// VR: broken (why)` | The binding has no usable VR address. See the comment for the reason |
| No tag | Unknown |

On flat, an ID records a match in the executable. Check the [bench results](#fo4-re-bench) for in-game evidence.

> [!WARNING]
> A binding with an explicit zero for this runtime can be checked with `address()`. If a nonzero ID is missing
> from the installed Address Library, the lookup itself terminates the game.
> See [missing addresses](CommonLibF4/docs/runtime-support.md#missing-addresses) for both cases.

## Numbers

The same counting method was used for 3.0.0 (2026-12-30) and 2.0.0 (2026-12-10).

|  | 3.0.0 | 2.0.0 |
| --- | ---: | ---: |
| Engine functions you can call | 6,163 | 834 |
| - with an address on VR 1.2.72 | 6,075 | 828 |
| - with an address on 1.10.163 | 6,036 | 820 |
| - with an address on 1.10.984 | 5,984 | 663 |
| - with an address on 1.11.240 | 5,981 | 663 |
| - marked `verified` for VR | 243 | 0 |
| - marked `tested` for VR | 4,299 | 76 |
| - marked `checked` for VR | 1,016 | 75 |
| - marked `broken` for VR | 88 | 6 |
| - without a mark for VR | 517 | 677 |
| Engine globals, settings and singletons | 534 | 110 |
| Game events you can listen to | 182 | 23 |
| Classes and structs | 6,223 | 1,436 |
| - with a compile-time size check | 5,886 | 1,324 |
| Hook and patch sites | 481 | 23 |

### In-game test results

These counts come from the [FO4-RE-Bench snapshot for 3.0.0](https://github.com/ArthurHub/FO4-RE-Bench/tree/283bcca19de87637877761f42345ebb996255108/results).
Each row counts the last recorded outcome of each probe on that runtime. The results span multiple runs and
library revisions. Each probe records the commit and time of its run.

| Game | Passed | Failed | Skipped | Total |
| --- | ---: | ---: | ---: | ---: |
| VR 1.2.72 | 1,631 | 3 | 21 | 1,655 |
| 1.10.163 | 1,596 | 1 | 16 | 1,613 |
| 1.10.984 | 1,596 | 1 | 15 | 1,612 |
| 1.11.240 | 1,583 | 3 | 29 | 1,615 |

[Failures and skips at release](https://github.com/ArthurHub/FO4-RE-Bench/blob/283bcca19de87637877761f42345ebb996255108/docs/open-work.md#probes-that-fail-or-skip) ·
[Latest results](https://github.com/ArthurHub/FO4-RE-Bench/tree/main/results)

## FO4-RE-Bench

[FO4-RE-Bench](https://github.com/ArthurHub/FO4-RE-Bench) calls bindings in the running game and compares their
behavior with independent evidence, such as the game's type information or an observable effect.

- [Probes and usage examples](https://github.com/ArthurHub/FO4-RE-Bench/tree/main/src)
- [Evidence behind the VR tags](https://github.com/ArthurHub/FO4-RE-Bench/tree/main/tools/LibxseSync)
- [Engine notes](https://github.com/ArthurHub/FO4-RE-Bench/tree/main/docs/engine) on frames, threads, memory, saves, menus and VR
- [Havok measurements](https://github.com/ArthurHub/FO4-RE-Bench/blob/main/docs/havok.md)

## Build and test the library

From the repository root in an x64 Developer PowerShell with the
[build prerequisites](CONTRIBUTING.md#prerequisites), run the VR suite without launching Fallout 4.

```powershell
cmake --preset build-debug-msvc-vcpkg-vr
cmake --build --preset debug-msvc-vcpkg-vr
ctest --preset vr
```

Replace `vr` with `flat` or `all` in all three commands for the other builds. See
[Contributing](CONTRIBUTING.md) for generated files, tests and address checks.

## Tools

| Tool | Purpose |
| --- | --- |
| [VRAddressCheck](VRAddressCheck/README.md) | Check addresses against the VR executable and address database, and report VR tags |
| [AEAddressMatch](AEAddressMatch/README.md) | Match 1.11.x Address Library IDs offline using the 1.10.984 and 1.11.x executables |
| [AddressLibDecoder](AddressLibDecoder/README.md) | Convert a flat Address Library `.bin` file to a text list of IDs and offsets |
| [AddressLibGen](AddressLibGen/README.md) | Assign new IDs to paired addresses and generate flat `.bin` files |
| [RTTIDump](RTTIDump/README.md) | Generate RTTI, vtable and NiRTTI headers from the running game |

## Credits

- Thanks to [Ryan McKenzie](https://github.com/Ryan-rsm-McKenzie) for original code.
- Thanks to [Alan Tse](https://github.com/alandtse) for the fork code.
- Thanks to [CharmedBaryon](https://github.com/CharmedBaryon) for [NG code](https://github.com/CharmedBaryon/CommonLibSSE-NG) and initial porting to F4 by [alandtse](https://github.com/alandtse)
- Thanks to maintainers of active forks:
  [po3](https://github.com/powerof3/CommonLibF4)
  [shad0wshayd3](https://github.com/shad0wshayd3/CommonLibF4)

What the library knows of the game comes from the four exes, and from what others found out first and made public. Each fact was
read again in the exes:

- [libxse/commonlibf4](https://github.com/libxse/commonlibf4): declarations and IDs of flat 1.11.x
- The VR Address Library ([files](https://www.nexusmods.com/fallout4/mods/64879),
  [database](https://github.com/alandtse/fallout_vr_address_library)) and the
  [Address Library](https://www.nexusmods.com/fallout4/mods/47327) for flat
- [F4SE and F4SEVR](https://f4se.silverlock.org/): names and layouts
- [f4_decomp](https://github.com/momusdigital/f4_decomp): names, callers and members of 1.10.163
- [BethesdaGhidraScripts](https://github.com/alandtse/BethesdaGhidraScripts): function names of 1.11.x
- The authors of open mods, among them [ArthurHub](https://github.com/ArthurHub) (Cheats-Tools, Immersive Flashlight, and FRIK
  with rollingrock), [brunocatani](https://github.com/brunocatani) (ROCK),
  [rollingrock](https://github.com/rollingrock) (FRIK, True Scopes, Better Scopes),
  [1001Bits](https://github.com/1001Bits) (Heisenberg), [CylonSurfer](https://github.com/CylonSurfer) (Virtual Holsters, Virtual Reloads)
  and the authors of Buffout 4. [FO4-RE-Bench](https://github.com/ArthurHub/FO4-RE-Bench/blob/main/docs/sources.md#mods) has the
  whole list

## License

[GPL-3.0-or-later](LICENSE) WITH [Modding Exception AND GPL-3.0 Linking Exception (with Corresponding Source)](EXCEPTIONS.md).
Specifically, the Modded Code is Fallout 4 (and its variants: Fallout 4 NG and Fallout 4 VR), and the Modding Libraries
are:

- [F4SE and F4SEVR](https://f4se.silverlock.org/)
- Windows

> [!IMPORTANT]
> This is a breaking change from the previous MIT license, starting with version 2.0.0. The Modding Exception only covers
> interoperation with Fallout 4 itself -- it does **not** cover plugin/mod code. A plugin that statically links
> CommonLibF4 forms a combined work with it and must itself be licensed under the GPL-3.0-or-later (or a GPL-compatible
> license), and its source released with its binaries; see [EXCEPTIONS.md](EXCEPTIONS.md) for the exact terms.

Every binary that links CommonLibF4 carries a license notice with the version it was built from, and writes it to the
debugger output (DebugView) when it first resolves an address.

Originally based on code under [MIT](licenses/LICENSE-MIT); versions before 2.0.0 remain under it.
