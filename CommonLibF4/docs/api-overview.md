# Find an API

Start with the task, then follow the header link for the signature, runtime availability and
[VR verification tag](../../README.md#what-works-on-vr). Names without a namespace below are in `RE`.
Include [`RE/Fallout.h`](../include/RE/Fallout.h) for engine types and [`F4SE/F4SE.h`](../include/F4SE/F4SE.h)
for the plugin interfaces.

[Plugin lifecycle and compatibility](#plugin-lifecycle-and-compatibility) ·
[Forms, actors and inventory](#forms-actors-and-inventory) ·
[Events, input and menus](#events-input-and-menus) ·
[World, physics and rendering](#world-physics-and-rendering) ·
[VR only](#vr-only)

## Plugin lifecycle and compatibility

[Build a plugin](getting-started.md) · [Choose runtimes](runtime-support.md) · [Check hook sites](hooks.md) · [Threads](threads.md)

| Task | Start with | Header |
| --- | --- | --- |
| Initialize logging and F4SE interfaces | `F4SE::Init`, `F4SE::InitInfo` | [API.h](../include/F4SE/API.h) |
| Declare plugin compatibility or listen for messages | `F4SE::PluginVersionData`, `F4SE::MessagingInterface` | [Interfaces.h](../include/F4SE/Interfaces.h) |
| Run work on the game thread or every frame | [A frame hook](hooks.md#a-complete-hook-run-work-on-the-game-thread) on `HookSites::OnIdleDemoteQueuedActors` or, on VR, `MainUpdateFrameTick` | [HookSites.h](../include/RE/Bethesda/HookSites.h) |
| Run work later on some thread of the game | `F4SE::TaskInterface::AddTask`, `AddUITask`. [Not the game thread](threads.md) | [Interfaces.h](../include/F4SE/Interfaces.h) |
| Save plugin data with a character | `F4SE::SerializationInterface`, `SetSaveCallback`, `SetLoadCallback`, `SetRevertCallback` | [Interfaces.h](../include/F4SE/Interfaces.h) |
| Register Papyrus functions | `F4SE::PapyrusInterface::Register` | [Interfaces.h](../include/F4SE/Interfaces.h) |
| Identify the current runtime | `REL::Module::IsVR`, `IsF4`, `IsNG`, `IsAE` | [Module.h](../include/REL/Module.h) |
| Interpret a binding's IDs | `REL::RelocationID`, `REL::VariantID` | [ID.h](../include/REL/ID.h) |
| Check an engine call or byte sequence | `HookSites::CallSite`, `HookSites::PatchSite` | [HookSites.h](../include/RE/Bethesda/HookSites.h) |

## Forms, actors and inventory

[Find references and inspect equipped stacks](actors-and-inventory.md)

| Task | Start with | Header |
| --- | --- | --- |
| Look up a loaded form by ID or editor ID | `TESForm::GetFormByID`, `GetFormByEditorID` | [TESForms.h](../include/RE/Bethesda/TESForms.h) |
| Look up a form by file and local ID | `TESDataHandler::LookupForm` | [TESDataHandler.h](../include/RE/Bethesda/TESDataHandler.h) |
| Find the player | `PlayerCharacter::GetSingleton` | [PlayerCharacter.h](../include/RE/Bethesda/PlayerCharacter.h) |
| Read a reference's position, cell or scene object | `TESObjectREFR::GetPosition`, `GetParentCell`, `Get3D` | [TESObjectREFRs.h](../include/RE/Bethesda/TESObjectREFRs.h) |
| Resolve a handle and hold the object | `BSPointerHandle::get` | [BSPointerHandle.h](../include/RE/Bethesda/BSPointerHandle.h) |
| Find an actor value such as health | `ActorValue::GetSingleton`, `ActorValueInfo` | [ActorValueInfo.h](../include/RE/Bethesda/ActorValueInfo.h) |
| Read actor height or an equipped item | `Actor::GetHeight`, `GetEquippedItem` | [Actor.h](../include/RE/Bethesda/Actor.h) |
| Count copies and visit stacks | `BGSInventoryList::GetCount`, `ForEachStack` | [TESObjectREFRs.h](../include/RE/Bethesda/TESObjectREFRs.h) |
| Check equipment or quest status on one stack | `BGSInventoryItem::IsEquipped`, `IsQuestObject` | [BGSInventoryItem.h](../include/RE/Bethesda/BGSInventoryItem.h) |
| Equip and unequip items | `ActorEquipManager::EquipObject`, `UnequipObject` | [Actor.h](../include/RE/Bethesda/Actor.h) |

## Events, input and menus

[Log menu changes](events.md) · [Understand the Pip-Boy light](vr-lights-pipboy-camera.md#the-pip-boy-light)

| Task | Start with | Header |
| --- | --- | --- |
| Register or unregister a listener | `BSTEventSource`, `BSTEventSink` | [BSTEvent.h](../include/RE/Bethesda/BSTEvent.h) |
| Find the payload for a menu, inventory or damage event | `MenuOpenCloseEvent`, `TESContainerChangedEvent`, `TESHitEvent` | [Events.h](../include/RE/Bethesda/Events.h) |
| Check whether a menu is open or get the menu | `UI::GetMenuOpen`, `GetMenu` | [UI.h](../include/RE/Bethesda/UI.h) |
| Find the active input devices | `BSInputDeviceManager::GetSingleton` | [BSInputDeviceManager.h](../include/RE/Bethesda/BSInputDeviceManager.h) |
| Inspect input events | `InputEvent`, `ButtonEvent` | [InputEvent.h](../include/RE/Bethesda/InputEvent.h) |
| Find the reference under the activation ray | `ViewCasterBase::QActivatePickRef` | [ViewCaster.h](../include/RE/Bethesda/ViewCaster.h) |
| Control the Pip-Boy light | `PlayerCharacter::IsPipboyLightOn`, `ShowPipboyLight` | [PlayerCharacter.h](../include/RE/Bethesda/PlayerCharacter.h) |

## World, physics and rendering

[Cast rays and move bodies](havok.md) · [Change lights](vr-lights-pipboy-camera.md#changing-a-light-that-is-on) ·
[Project a point](vr-lights-pipboy-camera.md#the-camera)

| Task | Start with | Header |
| --- | --- | --- |
| Find the current cell | `TES::GetCurrentCell` | [TES.h](../include/RE/Bethesda/TES.h) |
| Check weather timing | `Sky::GetCurrentWeatherDuration`, `GetCurrentWeatherTimeElapsed` | [Sky.h](../include/RE/Bethesda/Sky.h) |
| Read the game time multiplier | `BSTimer::QGlobalTimeMultiplier` | [BSTimer.h](../include/RE/Bethesda/BSTimer.h) |
| Open a game resource stream | `BSResourceNiBinaryStream` | [BSResourceNiBinaryStream.h](../include/RE/Bethesda/BSResourceNiBinaryStream.h) |
| Get a cell's physics world | `TESObjectCELL::GetbhkWorld` | [TESForms.h](../include/RE/Bethesda/TESForms.h) |
| Cast a ray in game units | `bhkWorld::PickObject` | [BSHavok.h](../include/RE/Bethesda/BSHavok.h) |
| Lock the Havok world | `hknpBSWorld::ReadLock`, `WriteLock` | [hknpBSWorld.h](../include/RE/Havok/hknpBSWorld.h) |
| Find a scene object by name | `NiAVObject::GetObjectByName` | [NiAVObject.h](../include/RE/NetImmerse/NiAVObject.h) |
| Find the player's camera | `PlayerCamera::GetSingleton` | [TESCamera.h](../include/RE/Bethesda/TESCamera.h) |
| Project a world point or get a ray through a pixel | `NiCamera::WorldPtToScreenPt3`, `WindowPointToRay` | [NiCamera.h](../include/RE/NetImmerse/NiCamera.h) |
| Change a spotlight's cone or projected texture | `BSLight::SetShape`, `goboTexture` | [BSLight.h](../include/RE/Bethesda/BSLight.h) |
| Inspect the renderer and render targets | `BSGraphics::Renderer`, `BSGraphics::RenderTargetManager` | [BSGraphics.h](../include/RE/Bethesda/BSGraphics.h) |

## VR only

[Guard VR-only code in a cross build](runtime-support.md#compile-time-and-runtime-checks)

| Task | Start with | Header |
| --- | --- | --- |
| Read the room rotation | `VRWorldData::GetRoomRotation` | [VRWorldData.h](../include/RE/Bethesda/VRWorldData.h) |
| Read comfort or Pip-Boy settings | `VRSettings` | [VRSettings.h](../include/RE/Bethesda/VRSettings.h) |
| Find the primary or secondary wand's target | `ViewCasterPrimaryWand`, `ViewCasterSecondaryWand` | [ViewCaster.h](../include/RE/Bethesda/ViewCaster.h) |
| Get an eye's projection and origin for this frame | `VRRenderCamera::GetEyeViewProjection`, `GetEyePosAdjust` | [VRRenderCamera.h](../include/RE/Bethesda/VRRenderCamera.h) |
| Open or close the Pip-Boy in a VR-only build | `PipboyManager::OpenPipboyVR`, `ClosePipboyVR` | [PipboyManager.h](../include/RE/Bethesda/PipboyManager.h) |

## Finding more examples

Search [the headers](../include/RE) for the class or function name. Related types often share a file.
For example, `ActorEquipManager` lives in `Actor.h`. Search for the same symbol in the
[FO4-RE-Bench probes](https://github.com/ArthurHub/FO4-RE-Bench/tree/main/src/core/probes) to see how a
test sets up the call and checks its effect. If a name disappeared after an update, search the
[changelog](../../CHANGELOG.md) for the old spelling.
