#pragma once

#include "RE/Bethesda/bhkPhysicsSystem.h"
#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/Havok/hknpConstraintId.h"
#include "RE/Havok/hknpWorld.h"

namespace RE
{
	/**
	 * The bodies and constraints that one hknpPhysicsSystemData has in a world: what bhkPhysicsSystem::GetInstance gives.
	 * The bodies exist as long as it does, in the simulation or out of it.
	 */
	class __declspec(novtable) hknpPhysicsSystem :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpPhysicsSystem };
		static constexpr auto VTABLE{ VTABLE::hknpPhysicsSystem };

		enum class Flags : std::int32_t
		{
			kClonePowerableConstraintDatas = 1 << 0,
			kForceExportableConstraints = 1 << 1,
			kCreateConstraints = 1 << 2,
			kDefaultFlags = kClonePowerableConstraintDatas | kCreateConstraints
		};

		~hknpPhysicsSystem() override;  // 00

		/**
		 * Makes the bodies and constraints of a_data in a_world, at a_transform, on Havok's heap of this thread. It has one
		 * reference, the caller's. a_additionFlags are hknpWorld::CreateBody's.
		 */
		[[nodiscard]] static hknpPhysicsSystem* Create(const hknpPhysicsSystemData* a_data, hknpWorld* a_world, const hkTransformf& a_transform, hknpWorld::AdditionMode a_additionMode, std::uint8_t a_additionFlags = 0, Flags a_flags = Flags::kDefaultFlags)
		{
			void* memory = hkMemoryRouter::GetInstance().heap->BlockAlloc(sizeof(hknpPhysicsSystem));
			return memory ? static_cast<hknpPhysicsSystem*>(memory)->ctor(a_data, a_world, a_transform, a_additionMode, a_additionFlags, a_flags) : nullptr;
		}

		/**
		 * Adds the bodies that aren't in the simulation yet. bhkWorld::AddPhysicsSystem is this under the game's lock.
		 * @param a_startDeactivated          The bodies sleep until something wakes them
		 * @param a_constraintActivationMode  The game's code doesn't read it
		 */
		void AddToWorld(hknpWorld::AdditionMode a_additionMode, bool a_startDeactivated, std::int32_t a_constraintActivationMode = 0)
		{
			using func_t = void (*)(hknpPhysicsSystem*, hknpWorld::AdditionMode, std::uint8_t, std::int32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(189542, 2255984) };  // VR: tested
			func(this, a_additionMode, a_startDeactivated ? std::uint8_t{ 1 } : std::uint8_t{ 0 }, a_constraintActivationMode);
		}

		/**
		 * Takes the bodies out of the simulation, without destroying them. bhkWorld::RemovePhysicsSystem is this under the
		 * game's lock.
		 */
		void RemoveFromWorld()
		{
			using func_t = decltype(&hknpPhysicsSystem::RemoveFromWorld);
			static REL::Relocation<func_t> func{ REL::RelocationID(773481, 2255985) };  // VR: tested
			func(this);
		}

	private:
		hknpPhysicsSystem* ctor(const hknpPhysicsSystemData* a_data, hknpWorld* a_world, const hkTransformf& a_transform, hknpWorld::AdditionMode a_additionMode, std::uint8_t a_additionFlags, Flags a_flags)
		{
			using func_t = decltype(&hknpPhysicsSystem::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1097352, 2255982) };  // VR: tested
			return func(this, a_data, a_world, a_transform, a_additionMode, a_additionFlags, a_flags);
		}

	public:
		// members
		hkRefPtr<const hknpPhysicsSystemData> data;           // 10
		hkRefPtr<hknpWorld>                   world;          // 18
		hkArray<hknpBodyId>                   bodyIds;        // 20 - 0x7FFFFFFF for a body that wasn't made
		hkArray<hknpConstraintId>             constraintIds;  // 30
	};
	static_assert(sizeof(hknpPhysicsSystem) == 0x40);
}
