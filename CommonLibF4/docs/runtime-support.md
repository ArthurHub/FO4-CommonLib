# Runtime support

Choose the DLLs you plan to ship before using fields from the headers. A VR-only DLL and a flat-only DLL can
share source code while compiling different layouts. A single DLL for both needs runtime accessors, and a wrong field
read there gives no error. Choose it only when you need one file for both games.

## Choose a build

Pass these options when configuring the project that adds `CommonLibF4`. Use a separate build directory for
each configuration so CMake does not carry over an earlier choice.

| Build | Configure arguments on a fresh cache | Library test preset |
| --- | --- | --- |
| VR only | `-DENABLE_FALLOUT_F4=OFF -DENABLE_FALLOUT_NG=OFF` | `vr` |
| Flat only | `-DENABLE_FALLOUT_VR=OFF` | `flat` |
| Cross | All enabled by default | `all` |

`ENABLE_FALLOUT_F4` means 1.10.163, `NG` means 1.10.984, `AE` means 1.11.x and `VR` means 1.2.72.
AE defaults to on when NG is enabled and is disabled when NG is off. Only 1.11.240 has been checked for AE.
The [CMake target](../CMakeLists.txt) publishes these definitions to your plugin.

Keep your [plugin exports](getting-started.md#create-the-project) consistent with your selection.
Reject unsupported versions in `F4SEPlugin_Query` for VR and 1.10.163. For newer flat loaders, review both the
address and layout flags and the compatible versions in `F4SEPlugin_Version`. Check the exact runtime in
`F4SEPlugin_Load` before initialization if your plugin needs a specific executable.

## Compile-time and runtime checks

- `#ifdef ENABLE_FALLOUT_VR` includes code in both VR-only and cross builds.
- `#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)` selects VR-only layouts.
- `REL::Module::IsVR()` checks the running game. On flat, `IsNG()` includes AE. Check `IsAE()` first when
  you need to distinguish them. See [Module.h](../include/REL/Module.h).

For example, [VRWorldData](../include/RE/Bethesda/VRWorldData.h) is declared only when VR support is compiled in.
This function returns a copy of the room rotation once the VR world exists.

```cpp
#include "RE/Fallout.h"

std::optional<RE::NiMatrix3> RoomRotation()
{
#ifdef ENABLE_FALLOUT_VR
    if (REL::Module::IsVR()) {
        if (auto* world = RE::VRWorldData::GetSingleton()) {
            return world->GetRoomRotation();
        }
    }
#endif
    return std::nullopt;
}
```

## Reading fields in a cross build

A runtime check cannot change the offsets the compiler used for direct field access. A cross build has one layout for
each class, mostly flat's, and [for a few classes VR's](#classes-that-differ-in-a-cross-build). For example,
[NiCamera](../include/RE/NetImmerse/NiCamera.h) declares the flat layout.
On flat, the frustum is stored at `0x160`. On VR, a pointer to it is at `0x200`.
Use the following accessors on a live camera.

| Instead of reading | Use |
| --- | --- |
| `camera.viewFrustum` | `camera.GetViewFrustum()` |
| `camera.worldToCam` | `camera.GetWorldToCam()` |
| `camera.port` | `camera.GetPort()` |
| A node's child array by offset | [`node.GetRuntimeData()`](../include/RE/NetImmerse/NiNode.h) |

If an accessor is missing, check both layouts before adding one with `REL::RelocateMember`. Some fields also
change type, as the frustum does. See [VR layouts](vr-lights-pipboy-camera.md) for more examples.

### Classes that differ in a cross build

Calling the functions of these classes is safe. Reading or writing their members directly is not, on the game named in
the heading, unless the member comes before the first one that moves. The list compares the compiled layouts of 3.0.0.

**Wrong on flat.** These have VR's layout:

| Class | From | Use instead |
| --- | --- | --- |
| `PlayerCharacter` | flat `0x628` | `GetFirstPerson3D()`, or a function. The members it has from `Actor` are right, but for `ActorState::headTracking` on VR |
| `MiddleHighProcessData` | flat `0x1F8` | |
| `BSScript::Internal::VirtualMachine` | flat `0xA000` | |

**Wrong on VR.** These have flat's layout:

| Area | Classes |
| --- | --- |
| Scene graph | `NiNode`, `NiCamera`, `NiLight`, `NiGeometry` and all classes derived from them, `BSShadowFrustumLight`, `BSShadowDirectionalLight`, `ShadowSceneNode`, `BSCullingGroup`, `BSFaceGenManager`. Use `NiNode::GetRuntimeData()` for the children |
| Player and input | `PlayerCamera`, `PlayerControls`, `PlayerControlsData`, `ActivateHandler`, `LookHandler`, `ControlMap`, `BSInputDeviceManager`, `ViewCaster` and the classes around it |
| Actors and combat | `ActorState` (`headTracking` only), `Projectile` and all classes derived from it, `VATS`, `BGSDismembermentManager`, `PowerArmorGeometry` |
| Menus | `IMenu` (`depthPriority`) and with it every menu. Most have more that moves, as the containers, the workbenches, the Pip-Boy, the workshop, the favorites and the terminals. `Inventory3DManager`, `DisplayItemModel`, `FlatScreenModel`, `PipboyManager`, `PipboyDataManager`, `PipboyMapData`, `FavoritesManager`, `MultiActivateManager`, `HUDRollover`, `HUDRolloverModel`, `HUDQuickContainerDataModel`, `HUDSubtitleDisplayData`, `MoviePlayer`, `BGSMoviePlayer`, `BSScaleformRenderer` |
| World | `Sky`, `BGSDecalManager`, `BGSDecalNode`, `ImageSpaceManager`, `BGSSaveLoadGame`, `BGSDefaultObjectManager`, `ActorValueInfo` |
| Shaders and materials | `BSRenderPass`, `BSShaderAccumulator`, `BSShaderData`, `BSShaderMaterial` and all materials derived from it, `BSLightingShaderProperty`, `BSSkyShaderProperty`, `BSGrassShaderProperty`, `BSDFLightShader`, `BSDFCompositeShader` |

**Wrong on both games.** `BSTriShape` and all classes derived from it: `numTriangles` compiles to `0x120`, but is at `0x160` on
flat and `0x1A0` on VR. Use `GetTriShapeRuntimeData()`, and `GetDynamicRuntimeData()`, `GetSubIndexRuntimeData()` or
`GetInstanceRuntimeData()` of the derived class.

**Left out.** Some classes don't declare the members that differ, so using one is a compile error. These have an accessor:

| Class | Accessor |
| --- | --- |
| `BSGeometry`, and with it the shapes, lines and particles | `GetRuntimeData()` |
| `BSFadeNode` | `GetFadeNodeRuntimeData()` |
| `BSFlattenedBoneTree` | `GetBoneTreeRuntimeData()` |
| `TESDataHandler` | `GetRuntimeData()` |

A class that holds one of the classes above, as `HUDDataModel` does, has everything after it in the wrong place too. The size of a class can also
differ where no member does: don't allocate one with `sizeof`, and don't derive from one, without checking it.

For a class that isn't here, look in its header for an `#if` with `FALLOUT_CROSS_VR` or `ENABLE_FALLOUT_VR` around the members.

## Missing addresses

A binding can compile for a runtime that lacks the function. Read the relocation in the header and the
[VR tag](../../README.md#what-works-on-vr) before calling it.

- [`RelocationID(f4, ng, vr, ae)`](../include/REL/ID.h) takes Address Library IDs. Omitting VR uses the F4 ID.
  Omitting AE uses the NG ID.
- `VariantID(f4, ng, vrOffset, ae)` takes an executable-relative offset for VR. The flat arguments are still IDs.
- An explicit zero marks an unavailable address. For example,
  [`BGSObjectInstanceExtra::LoadAndAttach3D`](../include/RE/Bethesda/BSExtraData.h) has zero for VR.
  VR uses `LoadAndAttach3DVR` with an extra scale argument.

The distinction between an unsupported binding and a missing database entry matters when writing a fallback.

| What happened | When it fails | What to do |
| --- | --- | --- |
| The selected `RelocationID` or `VariantID` argument is zero | `address()` returns zero. Using that [relocation](../include/REL/Relocation.h) through a call, `get()`, dereference or write terminates the game | Check `address()` before use. If the wrapper hides the relocation, select the correct wrapper before calling it |
| The binding requests a nonzero ID absent from the loaded database | [`IDDB::id2offset`](../src/REL/IDDB.cpp) reports the ID and version and terminates the game during lookup, even when constructing a relocation | Check the installed database and the binding's ID for this runtime. An `address()` guard comes too late |
| The database file is missing or the VR library is too old | Initialization stops before the plugin can use the database | Check [the required files](getting-started.md#troubleshooting) |

A nonzero address alone cannot confirm a signature or behavior. For a hook, also [verify the original instruction](hooks.md).
