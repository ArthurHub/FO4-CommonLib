#pragma once

// hknpBSWorld — Bethesda's subclass of hknpWorld
//
// The hknpWorld that a bhkWorld wraps (cell->GetbhkWorld(), then FromBhkWorld) is an
// hknpBSWorld.
// Bethesda adds a read/write lock to it; hold the write lock while changing bodies or
// shapes from outside the physics step, as the engine's own Papyrus SetMotionType worker
// does around its motion change.
//
// Usage:
//   auto* world = RE::hknpBSWorld::FromBhkWorld(cell->GetbhkWorld());
//   if (world) {
//       RE::hknpBSWorld::WriteLock lock{ *world };
//       world->SetBodyShape(bodyId, newShape);
//   }

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Havok/hkMap.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hknpShape.h"
#include "RE/Havok/hknpWorld.h"

namespace RE
{
	class bhkWorld;
	class hknpScaledConvexShape;

	class hknpBSWorld :
		public hknpWorld  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBSWorld };
		static constexpr auto VTABLE{ VTABLE::hknpBSWorld };

		static constexpr REL::RelocationID MarkForWriteID{ 1017544, 2277691 };   // FO4VR 0x141DF5FB0
		static constexpr REL::RelocationID UnmarkForWriteID{ 312883, 2277692 };  // FO4VR 0x141DF5FD0

		/// Holds the world's write lock for the lifetime of the object.
		class WriteLock
		{
		public:
			explicit WriteLock(hknpBSWorld& a_world) :
				_world(a_world)
			{
				_world.MarkForWrite();
			}

			~WriteLock() { _world.UnmarkForWrite(); }

			WriteLock(const WriteLock&) = delete;
			WriteLock& operator=(const WriteLock&) = delete;

		private:
			hknpBSWorld& _world;
		};

		/// Holds the world's read lock for the lifetime of the object: reading bodies from outside the
		/// physics step needs it. The thread of a running step must not take it.
		class ReadLock
		{
		public:
			explicit ReadLock(hknpBSWorld& a_world) :
				_world(a_world)
			{
				_world.MarkForRead();
			}

			~ReadLock() { _world.UnmarkForRead(); }

			ReadLock(const ReadLock&) = delete;
			ReadLock& operator=(const ReadLock&) = delete;

		private:
			hknpBSWorld& _world;
		};

		/// The Havok world of a bhkWorld, or nullptr when a_bhkWorld is null, unreadable or has
		/// none. bhkWorld+0x60 holds it (bhkPhysicsSystem::HasInstanceInWorld compares the
		/// instance world with this field). The read is guarded (REL::guarded_read).
		[[nodiscard]] static hknpBSWorld* FromBhkWorld(const bhkWorld* a_bhkWorld) noexcept
		{
			if (!a_bhkWorld) {
				return nullptr;
			}
			return REL::guarded_read<hknpBSWorld*>(reinterpret_cast<std::uintptr_t>(a_bhkWorld) + 0x60).value_or(nullptr);
		}

		/// True when FO4VR's MarkForWrite and UnmarkForWrite start with the expected code.
		/// Both are `add rcx, 0x6D8; jmp` into the lock functions.
		[[nodiscard]] static bool VRCodeMatches()
		{
			static constexpr std::uint8_t code[]{ 0x48, 0x81, 0xC1, 0xD8, 0x06, 0x00, 0x00, 0xE9 };
			return REL::code_matches(MarkForWriteID.address(), code) &&
			       REL::code_matches(UnmarkForWriteID.address(), code);
		}

		/// Takes the write lock (the BSReadWriteLock at +0x6D8). Prefer WriteLock.
		void MarkForWrite()
		{
			using func_t = void (*)(hknpBSWorld*);
			static REL::Relocation<func_t> func{ MarkForWriteID };
			func(this);
		}

		/// Releases the write lock taken by MarkForWrite.
		void UnmarkForWrite()
		{
			using func_t = void (*)(hknpBSWorld*);
			static REL::Relocation<func_t> func{ UnmarkForWriteID };
			func(this);
		}

		/// Takes the read lock. Prefer ReadLock.
		void MarkForRead()
		{
			using func_t = decltype(&hknpBSWorld::MarkForRead);
			static REL::Relocation<func_t> func{ REL::RelocationID(1190448, 2277693) };  // VR: tested
			return func(this);
		}

		/// Releases the read lock taken by MarkForRead.
		void UnmarkForRead()
		{
			using func_t = decltype(&hknpBSWorld::UnmarkForRead);
			static REL::Relocation<func_t> func{ REL::RelocationID(485648, 2277694) };  // VR: tested
			return func(this);
		}

		// The setters below are the game's own over hknpWorld's. Most can be called during a physics step too, where
		// they queue the change, and they activate a body that is still waiting to be added.

		/// A motion to change.
		hknpMotion* AccessMotion(hknpMotionId a_motionId)
		{
			using func_t = decltype(&hknpBSWorld::AccessMotion);
			static REL::Relocation<func_t> func{ REL::RelocationID(979298, 2277680) };  // VR: tested
			return func(this, a_motionId);
		}

		void ActivateBody(hknpBodyId a_bodyId)
		{
			using func_t = decltype(&hknpBSWorld::ActivateBody);
			static REL::Relocation<func_t> func{ REL::RelocationID(1259285, 2277677) };  // VR: tested
			return func(this, a_bodyId);
		}

		/// Gives a keyframed body the velocity that brings it to the pose in a_deltaTime seconds.
		void ApplyHardKeyFrame(hknpBodyId a_bodyId, const hkVector4f& a_position, const hkQuaternionf& a_rotation, float a_deltaTime)
		{
			using func_t = decltype(&hknpBSWorld::ApplyHardKeyFrame);
			static REL::Relocation<func_t> func{ REL::RelocationID(1272993, 2277676) };  // VR: tested
			return func(this, a_bodyId, a_position, a_rotation, a_deltaTime);
		}

		void SetBodyAngularVelocity(hknpBodyId a_bodyId, const hkVector4f& a_angularVelocity)
		{
			using func_t = decltype(&hknpBSWorld::SetBodyAngularVelocity);
			static REL::Relocation<func_t> func{ REL::RelocationID(1020581, 2277672) };  // VR: tested
			return func(this, a_bodyId, a_angularVelocity);
		}

		void SetBodyCollisionFilterInfo(hknpBodyId a_bodyId, std::uint32_t a_filterInfo, RebuildCachesMode a_cacheBehavior = RebuildCachesMode::kRebuild)
		{
			using func_t = decltype(&hknpBSWorld::SetBodyCollisionFilterInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(101950, 2277679) };  // VR: tested
			return func(this, a_bodyId, a_filterInfo, a_cacheBehavior);
		}

		/// Gives the body's motion infinite mass: it keeps the velocity it has, and nothing but a velocity moves it. Set the
		/// velocity to 0 for a body that has to stay. hknpWorld::SetBodyMass undoes it.
		/// @param a_cacheBehavior  The game's code doesn't read it
		void SetBodyKeyframed(hknpBodyId a_bodyId, RebuildCachesMode a_cacheBehavior = RebuildCachesMode::kRebuild)
		{
			using func_t = decltype(&hknpBSWorld::SetBodyKeyframed);
			static REL::Relocation<func_t> func{ REL::RelocationID(527037, 2277684) };  // VR: tested
			return func(this, a_bodyId, a_cacheBehavior);
		}

		void SetBodyLinearVelocity(hknpBodyId a_bodyId, const hkVector4f& a_linearVelocity)
		{
			using func_t = decltype(&hknpBSWorld::SetBodyLinearVelocity);
			static REL::Relocation<func_t> func{ REL::RelocationID(1552859, 2277671) };  // VR: tested
			return func(this, a_bodyId, a_linearVelocity);
		}

		/// Gives the body the static motion. hknpWorld::SetBodyMotion with a motion of its own undoes it.
		void SetBodyStatic(hknpBodyId a_bodyId, RebuildCachesMode a_cacheBehavior = RebuildCachesMode::kRebuild)
		{
			using func_t = decltype(&hknpBSWorld::SetBodyStatic);
			static REL::Relocation<func_t> func{ REL::RelocationID(1058828, 2277683) };  // VR: tested
			return func(this, a_bodyId, a_cacheBehavior);
		}

		/// @param a_activationBehavior  0 = auto-activate if sleeping
		void SetBodyTransform(hknpBodyId a_bodyId, const hkTransformf& a_transform, std::int32_t a_activationBehavior = 0)
		{
			using func_t = decltype(&hknpBSWorld::SetBodyTransform);
			static REL::Relocation<func_t> func{ REL::RelocationID(609585, 2277668) };  // VR: tested
			return func(this, a_bodyId, a_transform, a_activationBehavior);
		}

		void SetBodyVelocity(hknpBodyId a_bodyId, const hkVector4f& a_linearVelocity, const hkVector4f& a_angularVelocity)
		{
			using func_t = decltype(&hknpBSWorld::SetBodyVelocity);
			static REL::Relocation<func_t> func{ REL::RelocationID(1300379, 2277670) };  // VR: tested
			return func(this, a_bodyId, a_linearVelocity, a_angularVelocity);
		}

		// The game's own impulses (hknpBSWorld::applyBody*). They hide hknpWorld's functions of the same names: each calls
		// hknpWorld's, then also activates a body that still waits to be added to the world, which hknpWorld's alone don't.
		void ApplyBodyLinearImpulse(hknpBodyId a_bodyId, const hkVector4f& a_impulse)
		{
			using func_t = decltype(&hknpBSWorld::ApplyBodyLinearImpulse);
			static REL::Relocation<func_t> func{ REL::RelocationID(488591, 2721630) };  // VR: tested
			return func(this, a_bodyId, a_impulse);
		}

		void ApplyBodyAngularImpulse(hknpBodyId a_bodyId, const hkVector4f& a_impulse)
		{
			using func_t = decltype(&hknpBSWorld::ApplyBodyAngularImpulse);
			static REL::Relocation<func_t> func{ REL::RelocationID(222853, 2721631) };  // VR: tested
			return func(this, a_bodyId, a_impulse);
		}

		void ApplyBodyImpulseAt(hknpBodyId a_bodyId, const hkVector4f& a_impulse, const hkVector4f& a_position)
		{
			using func_t = decltype(&hknpBSWorld::ApplyBodyImpulseAt);
			static REL::Relocation<func_t> func{ REL::RelocationID(1539078, 2721632) };  // VR: tested
			return func(this, a_bodyId, a_impulse, a_position);
		}

		/**
		 * Removes a property of a body by its key, under the world's write lock.
		 */
		void ClearBodyProperty(hknpBodyId a_bodyId, std::uint16_t a_key)
		{
			using func_t = decltype(&hknpBSWorld::ClearBodyProperty);
			static REL::Relocation<func_t> func{ REL::RelocationID(634156, 2277678) };  // VR: checked
			return func(this, a_bodyId, a_key);
		}

		/**
		 * Wakes a body once it is added, when it still waits to be; does nothing for a body in the world already (the
		 * setters above call it first).
		 */
		void DeferActivationForPendingBody(hknpBodyId a_bodyId)
		{
			using func_t = decltype(&hknpBSWorld::DeferActivationForPendingBody);
			static REL::Relocation<func_t> func{ REL::RelocationID(565322, 2277696) };  // VR: checked
			return func(this, a_bodyId);
		}

		/**
		 * Gives a body's scaled convex shape another scale, and its body new caches.
		 */
		void SetScaledConvexShapeScale(hknpBodyId a_bodyId, hknpScaledConvexShape* a_shape, const hkVector4f& a_scale, hknpShape::ScaleMode a_mode)
		{
			using func_t = decltype(&hknpBSWorld::SetScaledConvexShapeScale);
			static REL::Relocation<func_t> func{ REL::RelocationID(1045112, 2277686) };  // VR: checked
			return func(this, a_bodyId, a_shape, a_scale, a_mode);
		}

		/**
		 * Sets this thread's flag that makes the setters above queue their changes, for ProcessDeferredCommands to make
		 * after the step; the physics' threads set it while they step. It is per thread, in the game's thread-local data.
		 * A setter queues in its thread's slot (the dword at 0x153C of that block, 0x152C on VR), which only the physics'
		 * threads have: on another thread, the main one included (-1), a setter called while it is set crashes.
		 */
		static void DeferPhysicsCommands(bool a_defer)
		{
			using func_t = decltype(&hknpBSWorld::DeferPhysicsCommands);
			static REL::Relocation<func_t> func{ REL::RelocationID(612602, 2277665) };  // VR: tested
			return func(a_defer);
		}

		/**
		 * Whether DeferPhysicsCommands is set on this thread. Its byte is at 0x1538 of the game's thread-local block
		 * (0x1528 on VR); the one after it, set with it, makes bhkWorld's functions skip the world's lock.
		 */
		[[nodiscard]] static bool AreCommandsDeferred() noexcept
		{
			static REL::Relocation<std::uint32_t*> tlsIndex{ REL::RelocationID(842564, 2787938) };  // VR: tested
			const auto*                            blocks = reinterpret_cast<std::uint8_t* const*>(__readgsqword(0x58));
			return blocks[*tlsIndex][REL::Module::IsVR() ? 0x1528 : 0x1538] != 0;
		}

		/**
		 * Makes the changes the setters of every world queued while DeferPhysicsCommands was set, from every thread's
		 * queue (one 0xA8-byte slot per physics thread, in one array for the game).
		 */
		static void ProcessDeferredCommands()
		{
			using func_t = decltype(&hknpBSWorld::ProcessDeferredCommands);
			static REL::Relocation<func_t> func{ REL::RelocationID(425828, 2277667) };  // VR: checked
			return func();
		}
		// members
		void*                     bsUserData;                   // 6D0
		BSReadWriteLock           worldLock;                    // 6D8
		BSTSet<std::uint32_t>     activateBodyPostCollideSet;   // 6E0 - the IDs of the bodies to activate once they are added
		BSSpinLock                activateBodyPostCollideLock;  // 710
		hkMultiMap<std::uint32_t> constrainedBodyFromBody;      // 718
	};
	static_assert(sizeof(hknpBSWorld) == 0x730);
}
