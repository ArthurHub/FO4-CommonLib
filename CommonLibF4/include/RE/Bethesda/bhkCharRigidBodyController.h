#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/bhkCharacterController.h"
#include "RE/Bethesda/bhkCharacterProxy.h"
#include "RE/Bethesda/bhkCharacterRigidBody.h"
#include "RE/Havok/hknpCharacterRigidBodyListener.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class bhkNPCollisionObject;

	/**
	 * A bhkCharacterController of the engine's.
	 */
	class __declspec(novtable) bhkCharRigidBodyController :
		public bhkCharacterController,         // 00
		public hknpCharacterRigidBodyListener  // 450
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharRigidBodyController };
		static constexpr auto VTABLE{ VTABLE::bhkCharRigidBodyController };

		/**
		 * Takes the body's new place and its contacts over, after the step of the physics world. a_released gets the
		 * collision objects to let go of once the world's lock is free.
		 */
		void AfterWholePhysicsUpdate(BSTArray<NiPointer<bhkNPCollisionObject>>* a_released)
		{
			using func_t = decltype(&bhkCharRigidBodyController::AfterWholePhysicsUpdate);
			static REL::Relocation<func_t> func{ REL::RelocationID(1105281, 2278655) };  // VR: checked
			return func(this, a_released);
		}

		// members
		bhkCharacterRigidBody      characterRigidBody;  // 460 - made in place
		std::uint64_t              pad478;              // 478
		bhkCharacterPointCollector collector;           // 480 - of the bumper's cast
	};
	static_assert(sizeof(bhkCharRigidBodyController) == 0x8A0);
}
