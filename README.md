# FO4-CommonLib

A fork of [alandtse/CommonLibF4](https://github.com/alandtse/CommonLibF4) for F4SE plugins of Fallout 4 VR (1.2.72)
and flat Fallout 4 (1.10.163, 1.10.984 and 1.11.240). It goes its own way because:
1. VR and pre-NG stopped getting updates upstream.
2. Almost all CommonLibF4 updates are in [libxse/commonlibf4](https://github.com/libxse/commonlibf4), which doesn't
   support VR.

It keeps upstream's names: the CMake target `CommonLibF4::CommonLibF4` and the namespaces `RE`, `REL` and `F4SE`.
[FO4-CommonFramework](https://github.com/ArthurHub/FO4-CommonFramework) is built on it.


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

[VRAddressCheck](VRAddressCheck/README.md) checks every address against a decrypted Fallout4VR.exe and the VR
address library, and reports the tags.

VR-only engine pieces with no address-library ID live in `RE/Bethesda/VR*.h`: `VRSettings` (the [VR] settings
the game reads), `VRWorldData` (the room rotation turning uses) and `VRRenderCamera` (the per-eye render camera). A wand's
activation ray and the reference it is on are `ViewCasterPrimaryWand` and `ViewCasterSecondaryWand` in `ViewCaster.h`.

The places mods hook or patch are in `RE/Bethesda/HookSites.h`, one declaration for every version of the game, each with
what the unpatched game has there; `Verify()` says whether it still does. `VRHookSites.h` and `FlatHookSites.h` keep the
names some of them had before.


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
- [vcpkg](https://github.com/microsoft/vcpkg), found by `VCPKG_INSTALLATION_ROOT`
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
