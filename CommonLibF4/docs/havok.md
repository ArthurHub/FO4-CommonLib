# Havok in this library

Fallout 4 and Fallout 4 VR use Havok 2014.1. Start with a [ray cast](#a-ray) to query the world or
[create a keyframed body](#a-body-of-your-own) to interact with it. Check the [common pitfalls](#what-goes-wrong)
before using either example in a plugin.

- The marks `// VR: tested`, `checked` and so on are explained in the [README](../../README.md#what-works-on-vr). Look at
  the mark of a function before you rely on it: a good part of `hknpWorld` is `checked`, which means that nobody has judged its
  effect in the game yet.
- Names that changed since version 2.0.0 are in the [changelog](../../CHANGELOG.md#havok).
- How the game uses Havok, with measurements, is in the
  [engine facts of FO4-RE-Bench](https://github.com/ArthurHub/FO4-RE-Bench/blob/main/docs/havok.md).

## Names

| Prefix | What it is |
| --- | --- |
| `bhk`, `hknpBS` | Bethesda's own layer around Havok |
| `hknp` | Havok's rigid bodies: worlds, bodies, motions, shapes |
| `hkp` | Constraints and their motors |
| `hkb`, `hka` | Behavior graphs, animation |
| `hcl` | Cloth |

## What is where

The headers are in `RE/Havok/`, those of the `bhk` classes in `RE/Bethesda/`. `RE/Fallout.h` includes all of them.

| To do this | Use | Header |
| --- | --- | --- |
| Get the world of a cell | `TESObjectCELL::GetbhkWorld`, then `hknpBSWorld::FromBhkWorld` | `TESForms.h`, `hknpBSWorld.h` |
| Cast a ray, and get the object it hits | `bhkWorld::PickObject` with a `bhkPickData` | `BSHavok.h`, `bhkPickData.h` |
| Name the layers of a ray or a body | `CollisionLayers`, `CFilter` | `CollisionLayers.h`, `bhkCharacterController.h` |
| Cast a ray or a shape, or ask for the bodies in a box | `hknpWorld::CastRay`, `CastShape`, `QueryAabb`, `GetClosestPoints` | `hknpWorld.h`, `hknpRayCastQuery.h`, `hknpAabbQuery.h` |
| Collect the hits | `hknpClosestHitCollector`, `hknpAllHitsCollector` | headers of the same names |
| Push, move or change the body of an object | `bhkNPCollisionObject` | `bhkCharacterController.h` |
| The same by the ID of a body | `hknpBSWorld` first, then its base `hknpWorld` | `hknpBSWorld.h`, `hknpWorld.h` |
| Make a body | `hknpBodyCinfo`, `hknpMotionCinfo`, `hknpWorld::CreateMotion`, `CreateBody` | `hknpBodyCinfo.h`, `hknpMotionCinfo.h` |
| Make a shape | `hknpSphereShape`, `hknpCapsuleShape`, `hknpConvexShape` (box, cylinder, hull), `hknpStaticCompoundShape`, `hknpDynamicCompoundShape` | headers of the same names |
| Join two bodies | `hknpConstraintCinfo`, the constraint data classes, `hknpWorld::CreateConstraint` | `hknpConstraintCinfo.h`, `hkpConstraintMotor.h` |
| Hear about contacts | `hknpWorld::GetEventSignal`, `GetEventSignalForBody` | `hknpEvents.h`, `hkSignal.h` |
| Change contacts while they are solved | a class of your own derived from `hknpModifier` | `hknpModifier.h`, `hknpContactJacobian.h` |
| Run code in each physics step | `bhkIWorldStepListener`, `bhkWorld::AddPhysicsStepListener` | `BSHavok.h` |
| Work with all bodies of an object | `bhkPhysicsSystem` | `bhkPhysicsSystem.h` |
| Work with a ragdoll | `hknpRagdoll` | `hknpRagdoll.h` |

## A ray

Pass two world positions in game units to [`bhkWorld::PickObject`](../include/RE/Bethesda/BSHavok.h).
It takes the read lock itself. This example returns the fraction of the segment at the first hit,
or an empty optional if the cell has no physics world or the ray missed.

```cpp
#include "RE/Fallout.h"

std::optional<float> HitFraction(const RE::TESObjectCELL& cell, const RE::NiPoint3& from, const RE::NiPoint3& to)
{
    auto* world = cell.GetbhkWorld();
    if (!world) {
        return std::nullopt;
    }

    RE::bhkPickData pick;
    pick.SetStartEnd(from, to);
    pick.collisionFilter.filter = RE::CollisionLayers::ITEM_PICK_FILTER;
    if (!world->PickObject(pick)) {
        return std::nullopt;
    }
    return pick.GetHitFraction();
}
```

Multiply the fraction by the segment length to get distance in game units. To identify the scene object,
call [`pick.GetNiAVObject()`](../include/RE/Bethesda/bhkPickData.h) after a hit and check for null.

## A body of your own

This ball follows a target and counts contact starts. Use a fresh `Ball` for each creation. Call `Follow` only
after `Create` succeeds, while the same world is active. Call `Destroy` before leaving that world and keep the
shape alive for several more frames while the game releases its caches.

FO4-RE-Bench exercises the individual operations on all four versions in
[`S5/own-body`](https://github.com/ArthurHub/FO4-RE-Bench/blob/main/src/core/probes/S5WorldProbes.cpp),
[`S7/keyframed-body` and `S7/contact-signal`](https://github.com/ArthurHub/FO4-RE-Bench/blob/main/src/core/probes/S7Probes.cpp).
The complete example has not been run in game.

```cpp
#include "RE/Fallout.h"
#include <atomic>

namespace
{
	constexpr std::uint32_t noBody = 0x7FFF'FFFF;

	struct Ball
	{
		RE::NiPointer<RE::bhkWorld>       world;
		RE::hkRefPtr<RE::hknpSphereShape> shape;
		RE::hknpBodyId                    id{ noBody };
	};

	std::atomic<std::uint32_t> g_contacts{ 0 };

	// Runs on a physics thread, inside the step: only note what happened.
	void OnContact(const RE::hknpEventHandlerInput&, const RE::hknpEvent& a_event)
	{
		const auto& contact = static_cast<const RE::hknpContactImpulseEvent&>(a_event);
		if (contact.status == RE::hknpContactImpulseEvent::Status::kStarted) {
			++g_contacts;
		}
	}

	bool Create(Ball& a_ball, const RE::NiPoint3& a_position, float a_radius)
	{
		if (a_ball.shape || !(a_radius > 0.0F)) {
			return false;
		}
		auto*       player = RE::PlayerCharacter::GetSingleton();
		const auto* cell = player ? player->GetParentCell() : nullptr;
		auto*       world = cell ? cell->GetbhkWorld() : nullptr;
		auto*       havok = RE::hknpBSWorld::FromBhkWorld(world);
		const auto* router = RE::hkMemoryRouter::GetInstancePtr();
		if (!havok || !router || !router->heap) {
			return false;  // no world, or this thread has no Havok heap
		}

		// Lengths in Havok's units.
		auto* sphere = RE::hknpSphereShape::CreateSphereShape({ 0.0F, 0.0F, 0.0F, 0.0F }, a_radius * RE::BS_TO_HK_SCALE);
		if (!sphere) {
			return false;
		}
		a_ball.shape = RE::hkRefPtr<RE::hknpSphereShape>{ sphere };
		sphere->RemoveReference();  // the one from CreateSphereShape: the pointer above holds its own

		RE::CFilter filter;
		filter.SetCollisionLayer(RE::COL_LAYER::kClutter);

		RE::hknpBodyCinfo body;
		body.shape = sphere;
		body.position = RE::NI_TO_HK<RE::hkVector4f>(a_position);
		body.collisionFilterInfo = filter.filter;
		body.userData = 0;

		RE::hknpMotionCinfo motion;
		motion.InitializeAsKeyFramed(&body, 1);

		const RE::hknpBSWorld::WriteLock lock{ *havok };
		body.motionId = havok->CreateMotion(motion);
		if (body.motionId.value == 0 || body.motionId.value >= static_cast<std::uint32_t>(havok->motionManager.motions.size())) {
			return false;
		}
		a_ball.id = havok->CreateBody(body);
		if (a_ball.id.value == noBody) {
			havok->DestroyMotions(&body.motionId, 1);
			return false;
		}
		a_ball.world = RE::NiPointer<RE::bhkWorld>{ world };

		havok->EnableBodyFlags(a_ball.id,
			std::to_underlying(RE::hknpCollisionFlagsEnum::kRaiseContactImpulseEvents),
			std::to_underlying(RE::hknpWorld::RebuildCachesMode::kRebuild));
		havok->GetEventSignalForBody(RE::hknpEventType::kContactImpulse, a_ball.id)->Subscribe(&OnContact);
		return true;
	}

	// Each frame, with the frame's time in seconds.
	void Follow(const Ball& a_ball, const RE::NiPoint3& a_target, float a_deltaTime)
	{
		auto* havok = RE::hknpBSWorld::FromBhkWorld(a_ball.world.get());
		if (!havok || a_ball.id.value == noBody || !(a_deltaTime > 0.0F)) {
			return;
		}
		const RE::hkQuaternionf          upright{ { 0.0F, 0.0F, 0.0F, 1.0F } };
		const RE::hknpBSWorld::WriteLock lock{ *havok };
		havok->ApplyHardKeyFrame(a_ball.id, RE::NI_TO_HK<RE::hkVector4f>(a_target), upright, a_deltaTime);
	}

	// Before the player leaves the world. Keep the shape for some frames after this.
	void Destroy(Ball& a_ball)
	{
		auto* havok = RE::hknpBSWorld::FromBhkWorld(a_ball.world.get());
		if (havok && a_ball.id.value != noBody) {
			const RE::hknpBSWorld::WriteLock lock{ *havok };
			havok->DestroyBodies(&a_ball.id, 1);
			a_ball.id.value = noBody;
		}
	}
}
```

For a body that falls and can be pushed, call `InitializeWithMass(&body, 1, mass)` in place of `InitializeAsKeyFramed`
and omit `Follow`. For a static body, omit motion creation and its validation, set `body.motionId` to `{ 0 }`,
and skip both `Follow` and the `DestroyMotions` failure cleanup. Motion 0 is shared by all static bodies.

## What goes wrong

**Units**

- Havok counts in units of 69.99125 game units, seconds and kilograms. Convert with `NI_TO_HK` and `HK_TO_NI`, or with
  `BS_TO_HK_SCALE` and `HK_TO_BS_SCALE`, all in `BSHavok.h`. `PickObject` and `SetStartEnd` take game units. The functions of
  `hknpWorld` take Havok's.

**Threads and locks**

- Take `hknpBSWorld::WriteLock` to change bodies, and `ReadLock` to read them from outside the physics step.
- `bhkWorld::PickObject` takes the read lock itself. Hold `ReadLock` around direct `hknpWorld` queries.
  Havok's internal access check provides no synchronization.
- Contact events, modifiers and step listeners run inside the step, often on a physics thread. Do not take the lock there. Do
  not add, remove or change bodies in an event or a modifier: note what has to happen, and do it after the step.
- Havok's memory needs a thread that has a `hkMemoryRouter`. No thread has one while plugins load. The `Create` functions of the
  shapes, and `new` of a collector or of constraint data, take their memory from there.

**Making and removing bodies**

- Create the shape, then the motion, then the body. In [`hknpBodyCinfo`](../include/RE/Havok/hknpBodyCinfo.h),
  `bodyId = 0x7FFFFFFF` requests automatic assignment. Leaving `motionId` at that value crashes the game.
  Give a static body motion 0 and a moving body a valid motion from the same world.
- Set `hknpBodyCinfo::userData` to 0. The game takes any other value for the address of its own collision object.
- A body does not own its shape. Keep a reference (`hkRefPtr`) as long as the body lives, and for some frames after, as the
  game frees its caches later.
- `hknpWorld::DestroyBodies` also gives back the motion. Its IDs may be used again for other bodies at once.
- A body that you made is gone with its world. Watch for a change of the player's cell.

**Moving bodies**

- Move a keyframed body by speed: `ApplyHardKeyFrame` gives it the speed that brings it to a place in the given time.
  `SetBodyTransform` puts it there at once, and may put it inside another body.
- `hknpBSWorld::SetBodyKeyframed` makes any moving body keyframed, and `hknpWorld::SetBodyMass` with its mass makes it dynamic
  again. Do not use `bhkNPCollisionObject::SetMotionType` for that on a body that you made yourself: it crashes.
- The angular velocity in `hknpMotion` is in the axes of the body.
- A body at rest falls asleep after 18 physics steps. Call `SetBodyDeactivationEnabled(id, false)` once to keep it awake.
- Above 60 frames per second, some frames have no physics step. If a VR hand must track every rendered frame,
  account for frames where the solver never moves the body.

**Reading bodies**

- `hknpBody` starts with the transform. The position in `hknpMotion` is the center of mass, which is another point for most
  bodies. The W values of the three columns of the rotation are the center of mass too: do not clear them.
- Several bodies can share one motion. Motion 0 is the one of all static bodies.
- Whether a body is dynamic, keyframed or static: `IsBodyDynamic`, `IsBodyKeyframed`, `IsBodyStatic`. The byte
  `hknpBody::qualityId` does not say it.
- `hknpBody::userData` of a body that a mod made may be anything. Check it before you use it as a pointer.

**Contacts**

- An event is raised only when one of the bodies has the flag for it: `kRaiseContactImpulseEvents` for
  `hknpEventType::kContactImpulse`. `hknpEvents.h` names the flag of each event.
- Do not keep the signal that `GetEventSignal` returns. It moves when another one is asked for.
- Friction and restitution are worked out when a contact begins. After a change of a material call
  `hknpMaterialLibrary::UpdateEntry`, or `RebuildBodyCollisionCaches` for the body.
- A world calls at most 8 modifiers for one kind of callback, and ignores a ninth without a word.

**Collision filter**

- The low 7 bits are the layer, bit 14 turns collisions off, and bits 16 to 31 are the group. A body with group 0 collides with
  every layer, whatever the table of layers says. Set a group with `CFilter::SetSystemGroup` if the layer has to count.

**Step listeners**

- The list of listeners is emptied after each update. Call `AddPhysicsStepListener` in every frame.
- `bhkWorld::Update` sets the solver's strength and number of steps each time. Your own values last only when you write them after
  `ScaleSolverInfo`, such as in a step listener.

**Constraints**

- Make the data with `Create`, give it to `CreateConstraint`, then call `RemoveReference`: the world has a reference of its own.
- Do not keep a pointer into the table of constraints. It moves when it grows. Keep the ID.
- A breakable constraint raises an event in each step above its threshold, and stays. Remove it yourself, after the step.
