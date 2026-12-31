# Changelog

Use this guide when updating a plugin that links FO4-CommonLib. Start with the checklist for your release,
then search for names your plugin uses. See the [API overview](CommonLibF4/docs/api-overview.md) for current headers.

**How versions work.** The version is `MAJOR.MINOR.PATCH`. A change that stops a plugin's code from compiling, or that
makes the same code do something else, raises the major version. New bindings raise the minor version, and corrections
the patch version. The version is in `CommonLibF4/CMakeLists.txt`, and every DLL that links the library carries it in its
license notice. A corrected address or offset does not count as a breaking change: the name now does what it says.

**Notes in the headers.** Many of the members and functions that changed have a comment that starts with `RENAMED:`,
`RETYPED:`, `CHANGED:`, `MOVED:` or `SPLIT:`. If a name you used is gone, search the headers for the old name.

## Unreleased

- **`write_call`, `write_branch`:** the jump or address in the trampoline is written before the game's code is changed, and
  a 5-byte call or jump that is already there changes by its offset alone. Before, another thread that ran the call at that
  moment could crash the game. They still return the original only once the hook is live
  ([hooks](CommonLibF4/docs/hooks.md#redirecting-a-call)).

## 3.0.0 - 2026-12-30

Changes since `v2.0.0`. **Check for behavior changes even if your plugin compiles.**

| If you are… | Read |
| --- | --- |
| Updating from 2.0.0 | [Before you update](#before-you-update) and [changes that still compile](#compiles-as-before-does-something-else) |
| Fixing a build | [Functions](#functions), [handles](#handles-by-reference), [overrides](#virtual-functions), [members](#members), [Havok](#havok), [hook sites](#hook-sites) and [other compile errors](#no-longer-compiles) |
| Using an unreleased commit after 2.0.0 | [Additional changes between releases](#if-you-used-a-commit-between-200-and-300) |
| Exploring the release | [New APIs](#new) and [corrections that require no code changes](#corrected-nothing-to-change) |

### Before you update

- **Players on VR need VR Address Library 1.14.0 or newer.** `F4SE::Init` checks it at the start of the game and tells the
  player when it is older (`IDDB::MINIMUM_VR_ADDRESS_LIBRARY`). Write it in your mod's requirements. 2.0.0 had no minimum.
- **Look at every use of the names in [Compiles as before, does something else](#compiles-as-before-does-something-else).**
  The compiler does not help there.
- **A plugin that overrides virtual functions** should mark each override with `override`. The compiler then names every
  one whose name or arguments changed.

### New

The [README](README.md#numbers) has the numbers. By area:

- **Actors, AI and combat:** detection, targets, the AI process and its procedures, packages, pathing, the movement
  controller, combat formulas, the difficulty's damage multiplier (`GamePlayFormulas::GetDifficultyMultiplier`), body parts
  (`Actor::GetBodyPartData`, `Actor::GetNodeFromBodyPart`), the place of `HandleHealthDamage` in the vtable
  (`Actor::HandleHealthDamageSlot`), and the values of `ACTOR_LOS_LOCATION`, for `Actor::CalculateLOSLocation`.
- **Events and input:** most of the game's event types with a source you can register at, and the input handlers.
- **Inventory:** stacks, extra data with its getters and setters, equipping, object mods.
- **World:** cells, references, locks, terrain, water, sky and weather, quests, scenes, dialogue, the story manager,
  conditions, magic, workshop and power.
- **Rendering:** cameras, culling, lights, shadows, shaders and their materials, the renderer's state, image space effects.
- **Menus:** the menus' layouts, the HUD, the Pip-Boy, message boxes, Scaleform.
- **Papyrus:** the script machine, its stacks, properties and timers.
- **Havok:** bodies, shapes, constraints and their motors, contact events, modifiers, queries, worlds of your own,
  ragdolls and the behavior graph. See [Havok in this library](CommonLibF4/docs/havok.md).
- **Files:** plugin files, saves, archives, the resource loader, textures.
- **VR:** the wands' casters and controllers, the menus in the world, the `[VR]` settings, the per-eye camera, the thread
  that draws the world. A dozen functions that take other arguments on VR have a form of their own there, whose name ends
  in `VR`.
- **Hook sites:** every place to hook or patch that the library knows is in `RE::HookSites`, with one declaration for every
  version of the game. `Verify()` says whether the game's code there is still as it was.
- **Ray casts:** `RE::CollisionLayers` names the collision layers and has sets of them (`ACTOR_LAYERS`,
  `INVISIBLE_LAYERS`, `TRANSPARENT_LAYERS`).
- **A handle from its value:** `explicit BSPointerHandle(native_handle_type)` turns `native_handle()` back into a handle, for
  code that keeps one in plain data. `get()` still checks its age.
- **Errors that name the binding.** Using a zero-address relocation displays the binding's source location and game version,
  then terminates the game process. This also applies to release builds.
- **Marks:** `// VR: verified`, `tested`, `checked` and `broken` say how far a binding is proven on VR
  ([what they mean](README.md#what-works-on-vr)). Some bindings that said `tested` in 2.0.0 now say `checked`. They did not
  change: nobody had seen their effect in the game.

### Compiles as before, does something else

#### In every build

| Name | 2.0.0 | 3.0.0 |
| --- | --- | --- |
| `BSContainer::ForEachResult` | `kContinue` 0, `kStop` 1 | `kContinue` 1, `kStop` 0, as in the game. Use the names, not numbers |
| `BS_BUTTON_CODE::kWheelUp`, `kWheelDown` | 0x10800, 0x10900 | 0x800, 0x900. A key saved as a number in a config has the old value |
| `BSAudioUtil::ClampFadeTimeSeconds` | returned seconds | returns milliseconds, at most 65535. A negative time gives 65535 |
| `Scaleform::GFx::State::StateType` | wrong from `kVirtualKeyboardInterface` on | the game's numbers. Use the names |
| `hknpBody::qualityId` | the byte at 0x7E | the byte at 0x72, which is the quality. The old one is `spuFlags` |
| `hknpBodyCinfo::qualityId` | the byte at 0x50 | the byte at 0x10, which is the quality. The old one is `spuFlags` |
| `BSLightingShaderProperty::stencilRef` | 32 bits, filler bytes | 16 bits, at the right place |
| `ContainerItemExtra::healthMult` | started at 100 | starts at 1.0, which is full health |
| `WorkbenchMenuBase::InitParams` | `inspectMode` true, `showFeaturedItemMessage` false | the other way round, as in the game |
| `CHANGE_TYPES::kLocationSpecRefs` | 1, by a typing error | `1 << 28` |
| `CombatUtilities::CalculateProjectileLOS` with a `bhkPickData` | a `bool` | the `NiAVObject*` that was hit, null for none. Compare it with null |

- **Arguments that had each other's names.** The types are the same, so a call written after the old names passes the
  wrong values:
  - `BGSLoadGameBuffer::LoadDataEndian(a_data, a_size, a_valueSize)`: the second was called an offset, the third the size.
  - `NiMatrix3::ToEulerAnglesZXY(a_z, a_x, a_y)`: the second and third were called y and x.
  - `Actor::SwitchRace(a_race, a_temporary, a_castPermanentMagic)`: the second was called `a_player`.
- **`BSInputEnableManager`:** its event sources, lock and flags are at the right offsets. `ForceUserEventEnabled` and
  `ForceOtherEventEnabled` now do what they say on every version. `ForceOtherEventEnabledVR` forces *user* events, and is
  deprecated: use `ForceOtherEventEnabled`.
- **`bhkWorld::EnableCollision` is static.** In 2.0.0 a call passed the world where the game takes the object. A call through
  a world still compiles and now works. It returns whether it did something.
- **`hknpBSWorld` has impulse functions of its own:** `ApplyBodyLinearImpulse`, `ApplyBodyAngularImpulse` and
  `ApplyBodyImpulseAt`. They hide those of `hknpWorld`, and also wake a body that still waits to be added.
- **Havok objects on Havok's heap.** `new` and `std::make_unique` of `hknpAllHitsCollector`, `hknpClosestHitCollector` and
  the constraint data classes ask Havok's heap for memory. This needs a thread that has a `hkMemoryRouter`. No thread has one
  while plugins load. An object on the stack, a member, or one made with `Create` is as before.
- **`hkpBallAndSocketConstraintData{}`** runs the game's constructor. It filled the object with zeros before.
- **`stl::emplace_vtable`** now terminates the game process if the runtime lacks the class. It used to return false.
- **[Missing addresses](CommonLibF4/docs/runtime-support.md#missing-addresses).** Check `address()` first.
  When it returns zero, a call, `get()`, `*`, `->` or a write through the relocation terminates the game process.
  `safe_write`, `safe_fill` and the trampoline also terminate the process on writes to the first 64 KiB.
  A nonzero ID absent from the database fails earlier, during lookup.
- **Class results of member functions.** If you declare your own `REL::Relocation` of a member function pointer, or use
  `REL::RelocateVirtual`, and the function returns a class or a union: it is now always returned through the hidden place
  after `this`, as the game's compiler does it. In 2.0.0 small structs were read from a register. Undo what you wrote to get
  round that. Free and static functions are called as you declare them.

#### In VR builds

- **Input handlers get the right events.** On VR a `BSInputEventUser` has three more virtual functions in front of the
  others: `OnVrWandTriggerAnalogEvent`, `OnVrWandTouchpadSwipeEvent` and `OnVrWandTouchpadPositionEvent`. 2.0.0 had them at the
  end, so an override of a menu, a camera state or another handler was called for another event than its name says. If your
  plugin worked round this, undo it.
- **Enumerators with other numbers.** Use the names:
  - `INPUT_DEVICE`: the VR wands (`kVive`, `kOculus`, `kWindowsMR`) are in the list, and `kKinect`, `kVirtualKeyboard` and
    `kTotal` come after them.
  - `INPUT_EVENT_TYPE::kNone` is 10, and `BSInputDeviceManager::BS_DEVICES::kTotal` is 7 (new: `kLeftWand`, `kRightWand`).
  - `CameraStates`: `kVR` is new, and `k3rdPerson` and all after it are one higher.
  - `TESObjectCELL::CELL_STATE`: VR has no `kAttachQueued`, so `kAttaching` is 6 and `kAttached` 7 (8 on flat).
  - `ImageSpaceManager`: VR has an effect of its own at 14 (`EFFECT_FULLSCREEN_VR`) and no rain splash, so the effects from
    there on have VR's numbers. `GetEffectIndex` translates them in a build for VR and flat at once.
- **`BSInputDeviceManager::IsGamepadConnected`** is false while the gamepad is switched off.
- **`Workshop::FreeBuild`** answers false. VR does not have that setting.

### No longer compiles

#### Functions

| Name | What to do |
| --- | --- |
| `BSGraphics::State::GetSingleton`, `BSGraphics::RenderTargetManager::GetSingleton` | They return a pointer now: write `->` for `.`. In 2.0.0 you got a copy |
| `PowerArmor::SwitchToPowerArmor` | No result any more, as the game gives none. Ask `PowerArmor::ActorInPowerArmor` |
| `BSInputEnableManager::EnableUserEvent`, `EnableOtherEvent` | No result any more |
| `ExtraDataList::SetBendableSplineInfo` | No result any more |
| `BGSLocalizedStringDL::GetDescription` | Gone, as it read past the object. Call `TESDescription::GetDescription` |
| `TESObjectREFR::GetEquipData` | Gone. The game's function in that place is `CollectPickNodes`, and there is no replacement |
| `BGSTerminal::Show` | Call it on the terminal. It was static |
| `Actor::RewardExperience` | The weapon is a `TESObjectWEAP*`, not a reference |
| `Actor::GetClosestBone` | The first point is written back: pass a variable |
| `VRViewCaster`, `VRViewCaster.h` | `ViewCasterPrimaryWand` in `ViewCaster.h`: `GetSingleton` for `GetPrimary`, `QActivatePickRef` for `GetActivatePickRef` |
| `hkMemorySystem::GetHeapSoftLimit(std::int32_t)` | `SetHeapSoftLimit` |
| `hknpWorld::AttachBodies(ids, count)` | `AttachBodies(parentId, ids, count, mode)`. It joins bodies into one that moves as one. A call made to get collisions is not needed: remove it |
| `hknpWorld::GetMaterial`, `GetMaterialLibrary`, `GetEventSignal`, `GetEventSignalForBody` | They return the real types, not `void*`: remove the casts |

A new overload or a new default argument makes `&Class::Function` ambiguous or changes its type. Name the overload you mean.
This is so for `BSGraphics::Renderer::IncRef` and `DecRef`, `BSRandom::UnsignedInt` and `Int`, `MenuControls::ForcePauseGame`
(flat), `SpellItem::Cast`, `MessageMenuManager::Create`, `BSScaleformManager::LoadMovie` and `InitMovieViewport`, and
`hknpWorld::SetBodyMotion`. Calls compile as before.

#### Handles by reference

The game reads a handle through a pointer, so these take a `const` reference now (`const ObjectRefHandle&`,
`const ActorHandle&`). A call compiles as before. An override does not:

- `PopulateMenuObj` of `ContainerMenuBase`, `ContainerMenu` and `BarterMenu`
- `PopulateInventoryItemObj` of `ExamineMenu` and `PowerArmorModMenu`
- `Actor::SetLastRiddenMount`

The same for `PlayerCharacter::QueueFastTravel`, `BGSSynchronizedAnimationManager::IsReferenceInSynchronizedScene`,
`BGSInventoryItem::FindAndWriteStackData`, `Workshop::SetSelectedEditItem`, `SitWaitMenu::OnEnterFurniture` and the
constructor of `InventoryItemDisplayData`, if you keep a pointer to one.

#### Virtual functions

For a plugin that calls or overrides them:

| 2.0.0 | 3.0.0 |
| --- | --- |
| `BaseFormComponent::InitComponent()` and its overrides | `InitComponent(TESForm* a_owner)` |
| `BGSBaseAlias::Load()`, `InitItem()` | `Load(TESFile* a_file)`, `InitItem(TESForm* a_owner)` |
| `BGSCharacterTint::Entry::CopyData(const Entry)`, returning `bool` | `CopyData(const Entry*)`, returning nothing |
| `BGSCharacterTint::Entry::SetFromTemplateDefault`, returning `bool` | returning nothing |
| `BGSSceneAction::CleanUpActionActor()` | `CleanUpActionActor(BGSScene* a_scene)` |
| `BGSSceneAction::Unk_01` to `Unk_05` | `Load`, `InitItem`, `OnDelete`, `ClearData`, `Copy` |
| `BGSSceneAction::Unk_0B` to `Unk_0E`, `Unk_11` | `LoadGame`, `SaveGame`, `Revert`, `InitLoadGame`, `GetActionPercentDone` |
| `BSGFxShaderFXTarget::AppendShaderFXInfos(BSTArray&, ...)` | takes `BSTAlignedArray&` |
| `TESLeveledList::GetChanceNone`, returning `std::int8_t` | returning `std::uint8_t` |
| `PipboyDataGroup::ProcessEvent` | gone |
| `BSInputEventUser::OnVREvent09`, `OnVREvent0A`, `OnVREvent0B` (VR) | gone: see the three wand events above |

#### Members

| 2.0.0 | 3.0.0 |
| --- | --- |
| `BSSkin::Instance::bonesData`, `bonesCount`, `bonesCapacity` | `bones`, a `BSTArray`. The old count was the room in the array, not the bones in it |
| `BSSkin::Instance::boneWorldXformData` and its two counts | `worldTransforms`, a `BSTArray` |
| `BSSkin::Instance::unk58`, `unkB8` | `processingBonesLock`, `allocatedSize` |
| `BSSkin::BoneData::transformArrayData`, `transformCount`, `secondaryData` | `transforms`, an array |
| `BSSkin::BoneData::BoneTransform::boundingSphereCenter`, `scale` | `bound`; the scale is in `skinToBone`, a `NiTransform` |
| `BSMemStorage::file`, `unk28` | `size`, `position`, `buffer`. The class is 0x38 bytes |
| `BSNavmeshClosedDoorInfo::iriangleIndex` | `triangleIndex` |
| `ExtraKeywords::keywordArray_maybe` | `keywordOverrides`, pairs of a keyword and whether it was removed |
| `ExtraLight::lightData`, a pointer | the `REFR_LIGHT` itself |
| `BIPOBJECT::handleList`, a `void*` | a `BSModelDB::HandleListHead`: the pointer is its `head` |
| `BGSLoadGameBuffer::unk20` | `bufferSize` |
| `BSScript::LinkerProcessor::unk28`, a `char*` | `forceReload`, a `bool` |
| `MuzzleFlash::unk00`, `unk02`, `unk04`, `unk08` | `enabled`, `updateLight`, `enableTimer`, `durationTimer` |
| `MuzzleFlash::unk20`, `unk30` | `light`, a `NiPointer<NiLight>`; `weaponSource`, a `TESObjectWEAP*` |
| `BSLight::unk0C0` to `unk0E0` | `associationHead`, `associationTail`, `associationCount`, `associationAllocator`, `associationLock` |
| `NiPointLight::unk17C` | `flickerPhases`, three floats. The constructor does not set them: a plugin that makes a light does |
| `ConeProjectile::expirationTimer`, `coneAngle` | gone. The class has `coneAngleTangent` and `initialCollisionRadius` |
| `NiExtraDataContainer::lock` | a `BSReadWriteLock` |
| `NiControllerManager::tempBlendSeqs`, bytes | typed |
| `BSAudioManager::stateFlags`, a number | a `REX::EnumSet` |
| `InventoryUserUIInterfaceEntry::stackIndex` | its elements are `std::uint16_t` |
| `LOADED_CELL_DATA::combinedGeometry`, a `void*` | typed |
| `BGSQuestInstanceText::journalStageItem`, 16 bits | 8 bits |
| `BSResource::Streamer::pad10000` | `queue` |
| `BSInputDeviceManager::devices`, by `INPUT_DEVICE` | by `BSInputDeviceManager::BS_DEVICES` |

The constant `VTABlE` of five classes derived from `BGSSceneAction` is `VTABLE`. The first base of `GameUIModel` is
`BSTEventSink<ColorUpdateEvent>`.

#### Havok

The game's own reflection data names these.

| 2.0.0 | 3.0.0 |
| --- | --- |
| `hknpBody::motionPropertiesId` | `qualityId`. It never was the preset of the motion: that is `hknpMotion::motionPropertiesId`. For the kind of a body use `IsBodyDynamic`, `IsBodyKeyframed`, `IsBodyStatic` |
| `hknpBody::shapeComplexity`, `deactivationIslandId` | `shapeSizeDiv16`, `broadPhaseId`. The second is unsigned: 0xFFFFFFFF while the body is not in the simulation |
| `hknpBodyCinfo::motionPropertiesId` | `qualityId`. For a keyframed body call `SetBodyMass(id, 0)` once it is made |
| `hknpBodyCinfo::reserved58` | `localFrame` |
| `hknpBodyCinfo::collisionLookAheadDistance`, a number | a `float` |
| `hknpMotion::maxLinearVelocity`, `maxAngularVelocity` | `maxLinearAccelerationDistancePerStep`, `maxRotationToPreventTunneling`. The speed limits are `hknpMotionProperties::maxLinearSpeed` and `maxAngularSpeed` |
| `hknpMotion::deactivationState`, `activationTickCounter` | `cellIndex`, `spaceSplitterWeight`. Whether a body sleeps: `hknpCollisionFlagsEnum::kIsActive` in its flags, or `bhkWorld::IsActive` |
| `hknpMotion::deactivationListIndex`, `internalData` | `solverId`; `linearVelocityCage` and `integrationFactor` |
| `hknpContactSignalData::separatingVelocities` | `contactImpulses`: they are impulses, not speeds |
| `hknpShapeInstance::transform`, `data` | `rotation`, `translation`, `scale`, `shape` and others, or `GetTransform()`, `GetScale()`, `GetShape()` |
| `hknpShapeInstanceId`, a `std::int16_t` | a struct: `{ index }` makes one, `.value` reads it |
| `hknpCompoundShapeCinfo::unk10`, `massConfig` (a `void*`) | `isMutable`, `hknpShape::MassConfig*` |
| `hknpConstraint::nextFreeLink` | `immediateId` |
| `hkpRagdollConstraintData::data` | named members |
| `hkpConstraintData::vtable`, `refCountAndFlags` | gone: it derives from `hkReferencedObject` |
| `bhkPhysicsSystem::vtable`, `refCountAndFlags` | gone: it derives from `NiObject` |
| `bhkPhysicsSystem::instance`, a `hknpPhysicsSystemInstance*` | a `hknpPhysicsSystem*` |
| `hknpPhysicsSystemData::vtable` | gone: it derives from `hkReferencedObject` |
| `hknpPhysicsSystemData::materialCinfos` and its count | `materials`, an array |
| `hknpPhysicsSystemData::constraintDescs`, `constraintCount` | `constraintCinfos`, an array |
| `hknpBSMouseSpringAction::vtable`, `refcountFlags`, `bodyId` | in its bases: it derives from `hknpUnaryAction` |
| `bhkPickData::collisionLayer`, `collectorStatus` | `layerMask`, the layers that a pick may hit; `collectorType` |
| `bhkPickData::field_DC`, `field_DE`, `field_DF` | `unkDC` and `maySkip`, `wasSkipped`, `padDF` |

#### Hook sites

The names in `VRHookSites` and `FlatHookSites` still work, and so do their `address()` and `Verify()`.

- For the member `site` use `address()`. For `target` as a number use `callee()`.
- `expected` is not a `constexpr` span, and has at most 64 bytes.
- Make a site of your own with the constructors of `HookSites::CallSite` and `HookSites::PatchSite`, not with `.name =`.

#### In VR builds

| 2.0.0 | 3.0.0 |
| --- | --- |
| `VRPlayerState::rightHandedMode`, `leftHandedMode` | `primaryWandHand`, `secondaryWandHand`. They say which hand holds each wand (0 left, 1 right), and are not two switches |
| `NiCamera::unk1B8`, `unk1D0`, `unk1E8` | `viewPositions`, `previousViewPositions`, `viewRotations` |
| `BSGraphics::CameraStateData::camViewData`, `posAdjust`, `currentPosAdjust`, `previousPosAdjust` | arrays of two, one for each eye |

Some members exist only in the flat game. A VR build does not have them any more, as it read other data there. They were in
`BSGraphics::Context`, `BSLightingShaderProperty`, `BSShaderData`, `BSUtilityShader`, `FlatScreenModel`, `FXWorkshopMenu`,
`ImageSpaceEffectPipboyScreen`, `ImageSpaceManager`, `PowerArmorGeometry` and `VATS`.

#### Rare

- Your own `DBTraits` for `BSResource::EntryDB` needs `kMaxRequests` and `kReleaseBuckets`. `BSModelDB` and `BSTextureDB` have
  theirs.
- `BSScript::Stack` cannot be copied. Hold a `BSTSmartPointer` to one.
- `BSScript::MemoryPage` is defined in `BSScript/IMemoryPagePolicy.h`. Remove a definition of your own.
- `GetByType<T>`, `HasType<T>` and `RemoveExtra<T>` of an `ExtraDataList` need a `T` with a `TYPE` of its own. If you declared
  an extra yourself, give it one.

### Corrected, nothing to change

Code that uses these gets the right result now. If you worked round one of them, remove the workaround.

**On every version**

- `REL::Relocation` of an engine member function that returns a class, as `Actor::GetCurrentWeapon`.
- Overloaded virtual functions that reached each other's place in the vtable: `NiStream::Load` and `Save`,
  `TESObjectREFR::GetEditorLocation`, `IVMSaveLoadInterface::GetObjectBySaveHandle`, `BSFile::ReadString` and `WriteString`, and
  the functions of graph variables. The load and save functions of `NiStream` are virtual, and link.
- `NiAVObject::Update` calls the game's function. The library's own copy left two counters of the update data unset.
- `ExtraDataList::RemoveExtra` for the last extra in the list: the next one added was lost.
- `NiNode(n)` allocates its children, and `AutoScrapBuffer` can be moved.
- `F4SE::QueryInterface::GetSaveFolderName` for a game from GOG or the Microsoft Store.
- `PlayerCharacter::GetSingleton` reads the pointer that the game reads.
- `BGSInventoryItem::GetStackCount` returns the count (it was a `bool`). `BGSInventoryItem::IsQuestObject` takes the index
  of one stack: -1 always gave false, and never meant "any stack".
- `CombatFormulas::CalculateAimModelWobble` returns a `float`.
- Functions that returned nothing and have a result: `Actor::StartCombat`, `AIProcess::EnterCombat`,
  `AIProcess::CreateMuzzleFlash`, `hknpActionManager::AddAction`, `bhkNPCollisionObject::GetPreviousLinearVelocity` and others.
- `BSSimpleList::begin() const` and `BSTObjectArena::push_back`. A new `BSTSmallArray` starts in its own storage, as the
  game's does.
- `Scaleform::GFx::MovieImpl` from `backgroundColor` to `focusRectContainerNode`.
- `BSResource::EntryDB<BSTextureDB::DBTraits>` has 1024 requests and 64 release queues, where it had 4096 and 512. Its
  `releaseQueue` and the members of `streamer` from `queue` on were read past the object.
- `RTTI` and `VTABLE` of `BGSBaseAlias` named another class.
- `IMessageBoxCallback` is aligned to 8 bytes, not 16. A callback class of your own may get smaller.
- Classes that the game makes on its heap are freed there. Releasing the last reference to one, or deleting one, gave the
  game's memory to the runtime of the plugin, which damaged the heap. Among them are `BipedAnim`, `EffectItem`,
  `MESSAGEBOX_BUTTON` and the script machine's `PropertyGroupInfo`, `Struct` and `Stack`. An object that you made with
  `RE::malloc` to get round it still works. The last reference to a `BipedAnim` takes its parts off the 3D, as in the game.
- `hkpRagdollConstraintData` runs the game's constructor. One made with `new` or on the stack crashed at its first virtual call.

**On 1.10.984 and 1.11.x**

- About 80 bindings that had an ID for 1.10.163 alone have IDs for the later versions.
- `GameScript::BindCObject` was the function beside it. A native function that gave a script an item of an inventory
  overwrote memory.
- The default objects from index 230 on, and `TESDataHandler::GetRuntimeData`, read the right place.
- `bhkWorld::PickObject`, `bhkPickData::GetHitFraction` and `bhkPickData::GetNiAVObject` have the right addresses.
- Vtable IDs that named another class are 0. The missing RTTI IDs of 1.11.x are there.

**On VR**

- The members of these are where VR has them: the projectiles, `PlayerCharacter`, `PlayerCamera`, the camera states,
  `PlayerControls`, the input devices, `VATS`, `PowerArmorGeometry`, `FavoritesManager`, `ImageSpaceManager`,
  `Interface3D::Renderer`, `ActorValueInfo`, `BGSSaveLoadManager`, many menus
  (workshop, container, barter, examine, Pip-Boy, message box, holotape, power armor), and the renderer's `Context`, `State`,
  `RenderTargetManager` and `RendererShadowState`. If your plugin adds an offset of its own to reach one, use the member
  and remove the offset: `PlayerCharacter::syncedXPChange`, for example, went from 0x1250 to 0x1280.
- `MiddleHighProcessData` from `headNode` to `animationVariableCache`, the active effects and the animation graph among them:
  they were read 8 bytes too early.
- `TESDataHandler::GetRuntimeData`, `ContainerMenu::TakeAllItems` and `SitWaitMenu::OnExitFurniture` work.
- The counters of `BSTLocklessQueue`, and the places of the virtual functions of `BSShader`.
- The `Ni_RTTI` addresses of 216 classes.
- Havok ray picks are tested: `bhkWorld::PickObject`, `bhkPickData` and `TESObjectCELL::GetbhkWorld`.

### If you used a commit between 2.0.0 and 3.0.0

Everything here came into the library after the tag `v2.0.0` and changed again before 3.0.0. If you built against 2.0.0, you
have not used these names, and need only the notes about what a function does. Members and virtual functions named `unk...`
and `Unk_...` got names in some thousand places. The offsets stayed, and many have a `RENAMED:` note with the old name.
Among them are:

- 39 game events: `TESTriggerEnterEvent` has `triggerRef` and `actionRef`, and `TESActiveEffectApplyRemoveEvent` has
  `casterRef`, `targetRef`, `activeEffectUniqueID` and `applied`
- the extra data of cells and references, `PackageLocation`, `TESCustomPackageData`, and what AI procedures, pathing and
  movement keep (`MovementControllerNPC`, `CombatAimController`, `CombatTargetSelector`)
- shader materials and properties, the parts of the sky (`Precipitation`), camera states, lights, casters, input devices,
  sounds (`BSGameSound`), `GameUIModel`, `SceneRenderState` on VR, and the classes of Havok and Scaleform
- about 175 virtual functions, with their arguments: override the declared form

#### Compiles as before, does something else

- **Arguments in another order or with another meaning:**
  - `BSScript::Internal::VirtualMachine::GetMethod` takes the function first, then the state.
  - `BSResource::Streamer::RequestAt` takes the size before the offset, `WaitForQuestStage` the stack ID third.
  - `CheckLimbExplodeOrDismember` gives dismember before explode. `GetTextureDimensionsAndMips` gives the mip count before
    the array size.
  - The last argument of `ValidateSignatureAndFixupNones` is the size of its error buffer.
  - `BSGraphics::Renderer::CopyTexture` takes the source first, then the target.
  - The last argument of `ShadowSceneNode::RemoveObject` is `a_queue`: true queues.
  - The last argument of `PowerUtils::PowerGrid::GatherPowered` is `a_isOff`: true counts the reference as switched off.
  - `Actor::ShouldAttackKillActor` takes the victim. `TESModel::QueueAddons` takes a load level.
    `TESObjectLAND::GetGrassParameters` takes a quadrant and a vertex.
  - The two arguments of `AddStateMachineTemplateToMap` had each other's names.
- **Another answer:**
  - `BSPreCulledObjects::QEnabled` answers whether they are in use. `QWantEnabled` is the switch that `QEnabled` was.
  - `GetRadius()` on an `Actor` is the actor's own, not the reference's.
  - `EntryDBBaseUtil::DemandEntryAction` gives an `ErrorCode`, where 0 is the good answer: turn a test of it round.
  - `ShadowSceneNode::AddQueuedLight` gives null, or the light the list already has for the same `NiLight`.
  - `TESCondition::CheckValue` passes on all of its value.
- **Other places:**
  - `ImageSpaceBaseData::DepthOfField` has `mode` before `vignetteRadius` and `vignetteStrength`.
  - `NiBillboardNode::FaceMode` has the game's numbers.
  - `BGSSaveLoadManager`'s queued load on VR, and `BGSChargenUtils::characterCustomizationTextureArraysHandles`, moved.
  - `CombatBlackboardMemberBase`, `MagicItemTraversalFunctor`, `BSTaskletGroupData`, `AimModel::Component` and
    `MobIterOperator` are 0x10 bytes, and `SaveLoadMagicCasterVisitor` 0x18. Build a class that derives from one again.
  - `CreateTextureRequestedCall` is 0 on 1.10.984 and later. Six hook sites that never fired on these versions are at the
    place that runs, with other registers live there. Test an address before you patch it.
- **`new` of `hkGeometry`** asks Havok's heap, as the classes above do.
- **`UpdateAnimationGraphManager`** has an overload: name it when you take its address.

#### No longer compiles

| Before | 3.0.0 |
| --- | --- |
| `ExtraDataList::GetInteraction`, with a result | none: test the pointer it fills |
| `BSGraphics::SaveD3D11TextureToFile`, with a result | none: look for the file |
| `ExtraDataList::GetModelSwap`, a `BGSMaterialSwap*` | a `TESModel*` |
| `Actor::ApplyAcceptedWeaponDraw` | `PlayerCharacter::YieldOrResistArrest` |
| `PlayerCharacter::SetGeometryAlpha` | `SetGeometryFade`: it sets the fade of a fade node, not the alpha of a material |
| `AIProcess::ForceWeaponDrawnSheathed` | `ResetWeaponRoundAndLight`, with the biped slot as third argument. It shows or hides the round on the weapon and hides the light. It draws and sheathes nothing |
| `TESAudio::GetLoadingMenuPauseCount` | `GetPlayerVoicePauseCount` |
| `DrawWorld::ClearDrawnMarks` | `ClearSunShadowFocusTargets`: it takes back the shadow maps that `SetSunShadowFocusTarget` gave out |
| `ApplyRenderTargets` | `SetCurrentViewportDefault`. The old name still works |
| `VRShadowSystem` | `VRRenderSettings`. The old name still works, but not in a forward declaration |
| `GroupBatchQueue` (VR) | `RenderSubmissionThread`, the thread that draws the world. The old name still works, but not in a forward declaration. `unk50` to `unkAC` are `queue`, `useJitter` and `running` |
| `BSGraphics::Renderer::unk01` to `unk04` (VR) | `stereoAllowed`, `stereo`, `scoped`, `scopePass` |
| `BSDistantTreeShader::unk118` | `currentTechniqueID` and `unk11C` |
| `BSShadowLight::shadowMapData`, `unk1B8` | `shadowMaps`, `shadowCasters` |
| `hkbnpRagdollInterface::disabledBones`, an array | a `hkBitField`: read it with `Get(bone)` |

- **Other arguments:**
  - `BGSPerkEntry::EvaluateConditions` has a third one, the caller's condition parameters.
  - `BSShaderUtil::GenerateWorldSpaceProjectionFromWorldSpaceVector` takes a direction and a `NiTransform`.
  - `BSGraphics::Renderer::UpdateStructuredBuffer` takes a `StructuredBuffer*`.
  - `TESDataHandler::SelectCell` writes a point back: pass a variable.
  - `BSLightingShaderProperty::LoadTextureSet` takes a path, a `const char*` that the game does not read.
  - `VirtualMachine::ProcessUnneededObjectCleanup` returns a `bool`.
  - `Workshop::FinishDestroyItem` takes a `NiPointer<TESObjectREFR>&`. A handle crashed it.
  - `BSShadowDirectionalLight::ComputeCullingPlanesFromHull` takes `NiPoint3A`.
  - `GameScript::PlayIdleAction` has the arguments of 1.10.984 there.
  - VR: `BSShaderAccumulator::MakeSortedGroupBatch` and `QueueGroup` take a `GroupBatchState*`, which you make on the stack from
    the camera and the accumulator. `DrawWorld::DrawSunLight` takes a `SunLightState`, the game's own.
- **`DetectionListener`:** its functions take the `ActorKnowledge*` whose detection it is about. Override
  `std::int32_t DetectionUpdated(ActorKnowledge*)` and return an `Actor::DETECTION_PRIORITY`, where 0 takes the listener off the
  list. `Unk_03` and `Unk_04` are `DetectionListenerAdded` and `DetectionListenerRemoved`.
- **Locks:** `ArchiveRegistrationListener::GetArchivesLock` returns a `BSNonReentrantSpinLock&`. Take it with `RE::BSAutoLock
  lock{ ... }`, and never twice on one thread. `TESWaterSystem::lock` is a `BSSpinLock`: use `lock()`, `try_lock()` and
  `unlock()`.
- **Filler bytes split around a lock:** 13 classes, among them `Archive`, `BSSmallBlockAllocator` and
  `BSWin32TaskletManager`. An index past the new end of an `unk` block reads the member behind it. The other `pad` members of
  `BSResource::Streamer` are gone.
- **`HelpMessageManager::messages`** is a `BSTArray` of the messages, not of pointers to them.
- **`BSCuller::sphereBounds`** is `[128][4][4]`. Four entries are kept together, so entry `i` is
  `sphereBounds[i / 4][...][i % 4]`.
- **`BSTScrapSet`** is the game's tree on the scrap heap, not a hash table. It has `size`, `empty` and `contains`, cannot be
  copied, and takes keys of 8 bytes. `PowerUtils::GatherPotentialConnectionsAroundRadiator` and
  `PowerUtils::PowerGrid::GatherPowered` fill one. Make it, pass it and ask it on one thread.
- **`BSFaceGenUtils::FaceGenData`** cannot be copied, and takes no designated initializers. Hold a `BSTSmartPointer` to one.
- **`BSWaterShaderProperty`** has `lightData`.
- **`BGSSaveLoadGame::referencesMap`**, `hknpSpaceSplitter::links` and the members of `hkbnpPhysicsInterface` have their types:
  remove the casts.
- **Havok's virtual functions** have their arguments: the callbacks of `hknpModifier`, `hknpSimulation::Collide` and `Solve`,
  the slots of `hkbPhysicsInterface` (`IsCollisionEnabled` returns a `hkBool`) and others. `BSGamepadDevice::SetVibration`
  takes the two strengths.
- **`BSSystemUtility`:** the two virtual functions for a DLC being owned or installed are deprecated.
  `GetAdditionalContentIsOwned` and `GetAdditionalContentIsInstalled` use the right place on each version.

#### Corrected, nothing to change

- `RenderTargetManager::CreateDepthStencilTarget` passes on a flag that 1.10.984 and later read.
- The two version checks of the archives have no hook site on 1.10.984 and later: their address is 0.
- VR: the render functions of the 3D interface and their setters were the ones beside them. The hook site
  `LoadingMenuPickGate` was one test too late.
- `GetMember` of `StartMenuBase`, `PauseMenu`, `MainMenu`, `BSLightingShader`, `BSDFLightShader` and `BSGraphics::State` gave
  the flat offsets on VR, in a build for both.
- `AddKeyword` of a keyword list with a type looks up that type. `TESDataHandler::GetCompiledFileCollection() const` returns
  the collection.
- `TESAudio::GetRadioPauseCount` counted the menus of another category on 1.10.984 and later.
- `hkAabb16` is aligned to 16 bytes. A box on the stack could crash `ActivateBodiesInAabb16`.
- `bhkNPCollisionObject::ApplyAngularImpulse` returns a `bool`.
- Eight more shader classes have `GetMember`, as their members lie further on from 1.10.984 on.
- `RenderSubmissionThread` (VR) has the game's functions that queue work for it, and `BSShaderManager::SetLoadedRange` passes on
  what VR takes.
- `CombatController`, `VATSCommand`, `FaceGenData`, `BSConnectPoint::Parent` and the script machine's timers and fragments are
  freed on the game's heap too.

#### What these functions do

Worth knowing before you call one. The comment at each says more.

- `NiCamera::WorldPtToScreenPt3` answers true for a point behind the camera too. Check the side first.
- `PlayerCamera::StopAutoVanityMode` does nothing on VR while the headset runs.
- `VATS::SetMode` with `kPlayback` only stores the mode on VR. VR sets the playback up in mode 2, `kPlaybackVR`.
- `bhkWorld::UpdatePosition` only marks the bodies. The next `Update` of each node moves its body.
- `GridCellArray::AttachToWorld` takes a place in the array, not the coordinates of a cell.
- `AttackBlockHandler::HandlePowerAttacks` crashes without a press before it.
- `DrawWorld::SetSunShadowFocusTarget`: `a_focus` only chooses which limit counts, and never takes a map back.
- `TESForm::ClearDataAllComponents` leaves the name, the value and the weight.
- `UIUtils::GetEffectHPGain` gives a share of the player's health, not an amount.
- `CombatController::ChangeStance` takes 0 as 1.
- `TESObjectREFR::CleanUpNewSpecialRef` takes the reference off the list of its location, and does not register it again.
- `ActorUtils::GetEquippedArmorDamageResistance` gives the rating of the worn armor over one limb. It takes the actor value of
  that limb's condition, as `leftAttackCondition`. Asked for the damage resistance it always gives 0.
- `LockpickingMenu::SendLockInfoToMenu` crashes when no lock is picked.
- `Workshop::GetEditItemReach` can be 1200 on VR.
- `CanScrapPlacementRef`, `GetAvailableCount`, `UpdateWirelessConnection`, `HandleReferenceEvent` and `MakeReferenceStatic` do
  more than their names say: read their comments.
- `BSResource::SDirectory2::Retrieve` with an `AsyncStream` crashes for a file of an archive that the game keeps in memory (the
  INI setting `SResourceArchiveMemoryCacheList`). Use the overload with a `Stream` for those.
- `Actor::GetHeight` keeps its first answer for an actor near the player. A later change of the actor's scale does not show.

## 2.0.0 - 2026-12-10

- **The license is GPL-3.0-or-later**, with the Modding Exception and the GPL-3.0 Linking Exception
  ([EXCEPTIONS.md](EXCEPTIONS.md)). Versions before 2.0.0 stay under the MIT license. A plugin that links the library has to
  have a license that is compatible with the GPL, and its source has to be released with it.
- Every DLL that links the library carries a license notice with the version it was built from.
- The fork is named FO4-CommonLib.
