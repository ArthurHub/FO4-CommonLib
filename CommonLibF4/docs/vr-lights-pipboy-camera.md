# VR layouts: lights, the Pip-Boy manager and the camera

Use this guide to [change a live light](#changing-a-light-that-is-on), [track the Pip-Boy light](#the-pip-boy-light)
or [project a world point](#the-camera). Check the build layout before writing to any field.

## Which build has which layout

In the engine, VR adds 0x40 bytes after the fields shared by both versions of `NiAVObject`.
The library keeps [`sizeof(NiAVObject)`](../include/RE/NetImmerse/NiAVObject.h) at 0x120 in every build.
Derived types such as [`NiLight`](../include/RE/NetImmerse/NiLight.h) account for the extra space themselves.
For example, `dimmer` is at 0x144 on flat and 0x184 on VR.

VR-only and flat-only builds use the corresponding layouts below. In a cross build, `NiCamera` and `NiLight`
use the flat layout even when the DLL runs on VR. Use runtime accessors such as `NiCamera::GetWorldToCam()`,
`GetViewFrustum()`, `GetPort()` and `NiNode::GetRuntimeData()`. For direct writes to VR light fields in
the examples below, use a VR-only build. See [runtime support](runtime-support.md#reading-fields-in-a-cross-build).

| Class | Size on flat | Size on VR | Header |
| --- | --- | --- | --- |
| `NiCamera` | 0x1A0 | 0x230 | `NetImmerse/NiCamera.h` |
| `NiLight` | 0x170 | 0x1B0 | `NetImmerse/NiLight.h` |
| `NiPointLight` | 0x190 | 0x1D0 | `NetImmerse/NiPointLight.h` |
| `BSLight` | 0x190 | 0x190 | `Bethesda/BSLight.h` |
| `Inventory3DManager` | 0x140 | 0x150 | `Bethesda/IMenu.h` |
| `PipboyManager` | 0x1F0 | 0x200 | `Bethesda/PipboyManager.h` |

`Inventory3DManager` is a member of `PipboyManager` and of the workshop, container, barter, examine and power armor menus. What
follows it in them is higher on VR too.

## Lights

[`TESObjectLIGH::GenDynamic`](../include/RE/Bethesda/TESBoundAnimObjects.h) copies the form's settings when it creates
a light. Editing the form later leaves existing lights unchanged. Choose the object that owns the value you need.

| Object | Role |
| --- | --- |
| `TESObjectLIGH` | Defaults from the plugin file |
| [`NiPointLight`](../include/RE/NetImmerse/NiPointLight.h) | Scene color, radius, brightness and attenuation, including for spotlights |
| [`BSLight`](../include/RE/Bethesda/BSLight.h) | Spotlight cone, projected texture (gobo) and light volume. `BSShadowLight` and its subclasses add shadow maps |

The flat attenuation offsets in `NiPointLight.h` are inferred from VR. Check them on the target runtime before writing.

### Changing a light that is on

| To change | Set |
| --- | --- |
| Color | `NiLight::diffuse`. `GenDynamic` divides each channel by 255 and negates the result for a negative light |
| Brightness | `NiLight::dimmer`. It starts as the fade value of the form |
| Radius | `NiLight::radius`, all three components |
| How it fades with distance | `NiPointLight::attenConstant`, `attenScalar`, `attenExponent`: the light at a distance is `attenConstant + attenScalar * pow(distance / radius, attenExponent)` |
| The softness of a spot light's edge | `BSLight::spot.falloffExponent`, at least 1 |
| The angle of a spot light | `BSLight::spot.cosHalfAngle`, the cosine of half the angle. Then build the cone again, see below |
| The texture it throws | `BSLight::goboTexture` |

After a change of a spot light's angle or radius:

1. Set `BSLight::shape` to `Shape::kNone`, then call `SetShape` with `Shape::kSpot`. `SetShape` returns early when the
   shape is unchanged. [BSLight.h](../include/RE/Bethesda/BSLight.h) gives the cone dimensions and describes the renderer lock.
2. Call `SetCameraFrustum` with angles in radians. Use `BSLight::camera` for the projected texture of a light without
   shadows or the shadow map's camera for a shadow light. The game resets the shadow map's near and far distances
   each frame but keeps the angle.

Other traps:

- A light that you make yourself has garbage in `NiPointLight::flickerPhases`. Set the three to 0.
- `ShadowSceneNode::AddLight` does not keep your `NiLight` alive. Hold a `NiPointer` to it.
- `BSShadowFrustumLight` has its near and far distance at another place on VR: use `GetNearClip` and `GetFarClip`.

### The Pip-Boy light

[`PlayerCharacter::IsPipboyLightOn`](../include/RE/Bethesda/PlayerCharacter.h) reports whether the light is on.
`ShowPipboyLight` recreates it with `GenDynamic` each time it switches on. Reacquire `pipboyLight` (the
`BSLight`) and `niPipboyLight` (the `NiLight`) and reapply any changes. Both pointers are empty while the light is off.

## The Pip-Boy manager

- `PipboyManager::InitPipboy` stores whether the light is on in `wasPipboyLightActive`, and then switches the light off. When the
  Pip-Boy closes it is switched on again. This is why the flashlight goes out while the Pip-Boy is open. In power armor
  the value is stored as false.
- `wasMotionBlurActive` does the same for motion blur.
- `RefreshPipboyRenderSurface` does not exist on VR. `EnablePipboyShader` does its work there.
- On VR, `OpenPipboyVR` and `ClosePipboyVR` open and close it as the button of the wand does. A build for VR alone has them.

## The camera

VR's `NiCamera` can have several views, one for each eye.

- `viewFrustums`, `viewPositions` and `viewRotations` have one entry for each view, and `numViews` is their number. The game fills the
  positions and rotations in each frame, in the space of the world.
- `viewFrustum` is a pointer on VR, and the value itself on flat. It is the frustum around all views, which culling uses.
  `GetViewFrustum` works on both.
- [`WorldPtToScreenPt3`](../include/RE/NetImmerse/NiCamera.h) can succeed for a point behind the camera.
  Check the fourth row of the matrix first. This example returns projected coordinates for a point in front
  of the camera. A point outside the viewport can still project successfully.

```cpp
#include "RE/Fallout.h"

std::optional<RE::NiPoint3> ProjectInFront(const RE::NiCamera& camera, const RE::NiPoint3& point)
{
    const auto& row = camera.GetWorldToCam()[3];
    const float w = row[0] * point.x + row[1] * point.y + row[2] * point.z + row[3];
    RE::NiPoint3 screen{};
    if (w <= 0.0F || !camera.WorldPtToScreenPt3(point, screen.x, screen.y, screen.z)) {
        return std::nullopt;
    }
    return screen;
}
```

The projected X coordinate increases from the left and Y from the bottom. For an overlay aligned to a specific
VR eye, use the current frame's [`VRRenderCamera`](../include/RE/Bethesda/VRRenderCamera.h) view-projection
matrix and position adjustment together. Eye 0 is left and eye 1 is right.
