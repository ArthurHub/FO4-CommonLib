# FO4-CommonLib

A fork of [alandtse/CommonLibF4](https://github.com/alandtse/CommonLibF4) for F4SE plugins of Fallout 4 VR (1.2.72)
and flat Fallout 4 (1.10.163, 1.10.984 and 1.11.240). It goes its own way because:
1. VR and pre-NG stopped getting updates upstream.
2. Almost all CommonLibF4 updates are in [libxse/commonlibf4](https://github.com/libxse/commonlibf4), which doesn't
   support VR.

It keeps upstream's names: the CMake target `CommonLibF4::CommonLibF4` and the namespaces `RE`, `REL` and `F4SE`.
[FO4-CommonFramework](https://github.com/ArthurHub/FO4-CommonFramework) is built on it.

It has the types of the game, the addresses of its functions and data on each version, and the places to hook: actors, AI and
combat, inventory, the world, events, menus, Papyrus, saves, rendering and Havok physics. What is new since 2.0.0 was read in the exes
of the four versions. Much of it, not all, has been seen to work in the running game: on VR each binding says how far it is
proven ([What works on VR](#what-works-on-vr)).

- [CHANGELOG.md](CHANGELOG.md): what changed, and what to do when you update
- [Havok in this library](CommonLibF4/docs/havok.md): physics, with an example
- [VR layouts of lights, the Pip-Boy and the camera](CommonLibF4/docs/vr-lights-pipboy-camera.md)


## Numbers

Version 3.0.0 on 2026-12-30, beside version 2.0.0 of 2026-12-10, counted the same way:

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
| - with an assert of their size | 5,886 | 1,324 |
| Hook and patch sites | 481 | 23 |

The marks speak of VR alone ([what they mean](#what-works-on-vr)). The `broken` ones have no address there.

Of the tests of [FO4-RE-Bench](#fo4-re-bench) that ran in the game, these passed: 1,631 of 1,655 on VR 1.2.72, 1,596 of 1,613 on
1.10.163, 1,596 of 1,612 on 1.10.984, and 1,583 of 1,615 on 1.11.240. On each version 1 to 3 failed, and the others were skipped
([why](https://github.com/ArthurHub/FO4-RE-Bench/blob/main/docs/open-work.md#probes-that-fail-or-skip)).


## Builds

The `ENABLE_FALLOUT_*` options pick the runtimes a build supports:

- **VR** (`ENABLE_FALLOUT_VR` alone): every type has VR's layout.
- **Flat** (`ENABLE_FALLOUT_F4`, `ENABLE_FALLOUT_NG` and `ENABLE_FALLOUT_AE`): 1.10.163, 1.10.984 and 1.11.x in one
  build. Its 1.11.x IDs are checked on 1.11.240 alone.
- **Cross** (VR with a flat runtime, which defines `FALLOUT_CROSS_VR`): one DLL for all of them. Each type keeps one game's layout,
  and only the accessors that switch at runtime (`GetRuntimeData`, `RelocateMember`) read the right field on both.


The unit tests, in `CommonLibF4/tests/`, run without the game, once as each game version the build supports. The presets
build them:

```
cmake --preset build-debug-msvc-vcpkg-vr
cmake --build --preset debug-msvc-vcpkg-vr
ctest --preset vr
```


## What works on VR

A tag on a relocation's line says how far you can trust it on VR:

| Tag | Means |
| --- | --- |
| `// VR: verified` | Tested, and a second, blind reading of the game's code agrees with its name, arguments, result and comment |
| `// VR: tested` | Seen to work in the game, by a test that looked at its effect or by a released mod. Its comment may still be off in a detail |
| `// VR: checked` | Address and arguments read in the VR binary, never seen to work. The description may be wrong: look at what your first call does |
| `// VR: broken (why)` | Known not to work on VR |
| none | Unknown on VR |

The evidence for a mark is in [FO4-RE-Bench](#fo4-re-bench). For the flat versions there are no marks: an ID there says that the
function was matched in that exe, and the bench's results say what ran.

[VRAddressCheck](VRAddressCheck/README.md) checks every address against a decrypted Fallout4VR.exe and the VR
address library, and reports the tags.

VR-only engine pieces with no address-library ID live in `RE/Bethesda/VR*.h`: `VRSettings` (the [VR] settings
the game reads), `VRWorldData` (the room rotation turning uses) and `VRRenderCamera` (the per-eye render camera). A wand's
activation ray and the reference it is on are `ViewCasterPrimaryWand` and `ViewCasterSecondaryWand` in `ViewCaster.h`.

The places mods hook or patch are in `RE/Bethesda/HookSites.h`, one declaration for every version of the game, each with
what the unpatched game has there; `Verify()` says whether it still does. `VRHookSites.h` and `FlatHookSites.h` keep the
names some of them had before.


## FO4-RE-Bench

[FO4-RE-Bench](https://github.com/ArthurHub/FO4-RE-Bench) is the plugin that this library is tested with. It calls the bindings in
the running game and compares what they do with something independent, such as the game's own type information or an effect that
can be seen. In its repository are:

- the [tests](https://github.com/ArthurHub/FO4-RE-Bench/tree/main/src), which also show how a binding is used
- the [latest result](https://github.com/ArthurHub/FO4-RE-Bench/tree/main/results) of each test on each version of the game
- the [evidence](https://github.com/ArthurHub/FO4-RE-Bench/tree/main/tools/LibxseSync) behind the marks: what was read in which exe,
  and how it was proven
- [facts about the engine](https://github.com/ArthurHub/FO4-RE-Bench/tree/main/docs/engine): how frames, threads, memory, saves,
  menus and VR work, and [Havok](https://github.com/ArthurHub/FO4-RE-Bench/blob/main/docs/havok.md)


## Tools

- [VRAddressCheck](VRAddressCheck/README.md): checks every address on Fallout 4 VR against a decrypted exe and the VR
  address library, and reports the `// VR:` tags.
- [AEAddressMatch](AEAddressMatch/README.md): gives each relocation its 1.11.x Address Library ID, matched offline
  from the 1.10.984 and 1.11.x exes.
- `AddressLibDecoder`: writes an Address Library `.bin` out as a text list of IDs and offsets.
- `AddressLibGen`: builds Address Library `.bin` files from ID and offset mappings.
- `RTTIDump`: an F4SE plugin that dumps the running game's RTTI and NiRTTI into ID headers (`NiRTTI_IDs.h`).


## General Requirements

- [Visual Studio](https://visualstudio.microsoft.com/) 2022 or 2026, x64 with the C++ desktop workload
- [CMake](https://cmake.org/) 3.21+ and [Ninja](https://ninja-build.org/), which the presets use
- [vcpkg](https://github.com/microsoft/vcpkg), found by `VCPKG_INSTALLATION_ROOT`. It installs the libraries this one needs, as
  [mmio](https://github.com/Ryan-rsm-McKenzie/mmio), [spdlog](https://github.com/gabime/spdlog) and Catch2 for the tests
- [pre-commit](https://pre-commit.com/), which formats with clang-format 16 and runs the repo's checks:
  `pre-commit install` once after cloning


## F4SE Plugin Requirements

### End User Dependencies

- VR: [VR Address Library for F4SEVR Plugins](https://www.nexusmods.com/fallout4/mods/64879) 1.14.0 or newer and
  [F4SEVR](https://f4se.silverlock.org/)
- Flat: [Address Library for F4SE Plugins](https://www.nexusmods.com/fallout4/mods/47327) and
  [F4SE](https://f4se.silverlock.org/)

### Development

- [Address Library for F4SE Plugins](https://www.nexusmods.com/fallout4/mods/47327)
- [VR Address Library for F4SEVR Plugins](https://www.nexusmods.com/fallout4/mods/64879)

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
