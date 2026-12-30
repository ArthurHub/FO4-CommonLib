# VR layouts: lights, the Pip-Boy manager and the camera

Fallout 4 VR lays some classes out differently from the flat game. This page is about the ones a mod meets when it changes a
light, the Pip-Boy or a camera, and about the traps in using them. The headers have every member with its offset.

## Which build has which layout

`NiAVObject` is 0x40 bytes larger on VR. The members of every class that derives from it are that much higher.

- A build for VR alone has VR's layout. A build for flat alone has the flat one.
- A build for VR and flat at once lays these classes out as flat, so on VR their members read the wrong place. Use an
  accessor that switches at runtime where there is one: `NiCamera::GetWorldToCam`, `GetViewFrustum` and `GetPort`,
  `NiNode::GetRuntimeData`.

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

Three objects make a light:

- `TESObjectLIGH`, the form, has the settings of the plugin file.
- `NiPointLight` is the light in the scene: color, radius, brightness and falloff. Every light from a form is one, spot lights
  too.
- `BSLight` is the renderer's side: the cone of a spot light, the texture it throws (gobo), and the volume it is drawn with.
  `BSShadowLight` and its subclasses add the shadow maps.

`TESObjectLIGH::GenDynamic` makes the second and third from the first. It copies the values of the form once. A change of the form
does not reach a light that exists: change the light itself, or make it again.

### Changing a light that is on

| To change | Set |
| --- | --- |
| Color | `NiLight::diffuse`. `GenDynamic` puts the color of the form divided by 255 there |
| Brightness | `NiLight::dimmer`. It starts as the fade value of the form |
| Radius | `NiLight::radius`, all three components |
| How it fades with distance | `NiPointLight::attenConstant`, `attenScalar`, `attenExponent`: the light at a distance is `attenConstant + attenScalar * pow(distance / radius, attenExponent)` |
| The softness of a spot light's edge | `BSLight::spot.falloffExponent`, at least 1 |
| The angle of a spot light | `BSLight::spot.cosHalfAngle`, the cosine of half the angle. Then build the cone again, see below |
| The texture it throws | `BSLight::goboTexture` |

After a change of a spot light's angle or radius:

1. Set `BSLight::shape` to `Shape::kNone`, then call `SetShape` with `Shape::kSpot`. `SetShape` does nothing when the shape is the
   same as before. Its comment has the numbers to pass.
2. Call `SetCameraFrustum` for the camera of the light: `BSLight::camera` for the texture of a light without shadows, or the camera
   of the shadow map. The near and far distances of a shadow map are set again in each frame. The angle is not.

Other traps:

- A light that you make yourself has garbage in `NiPointLight::flickerPhases`. Set the three to 0.
- `ShadowSceneNode::AddLight` does not keep your `NiLight` alive. Hold a `NiPointer` to it.
- `BSShadowFrustumLight` has its near and far distance at another place on VR: use `GetNearClip` and `GetFarClip`.

### The Pip-Boy light

`PlayerCharacter::pipboyLight` is the `BSLight` and `niPipboyLight` the `NiLight` of the Pip-Boy light. They are
empty while it is off. `IsPipboyLightOn` tells, and `ShowPipboyLight` switches it. That one makes the light with `GenDynamic` each
time, so your changes are gone after it was off.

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
- `WorldPtToScreenPt3` returns true for a point behind the camera too. Check the side first: the fourth row of `worldToCam` times the
  point is below 0 for a point behind it.
