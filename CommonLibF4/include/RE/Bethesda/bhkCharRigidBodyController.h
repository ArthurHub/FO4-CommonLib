#pragma once

#include "RE/Bethesda/bhkCharacterController.h"
#include "RE/Bethesda/bhkCharacterProxy.h"
#include "RE/Bethesda/bhkCharacterRigidBody.h"
#include "RE/Havok/hknpCharacterRigidBodyListener.h"

namespace RE
{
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

		// members
		bhkCharacterRigidBody      characterRigidBody;  // 460 - made in place
		std::uint64_t              pad478;              // 478
		bhkCharacterPointCollector collector;           // 480 - of the bumper's cast
	};
	static_assert(sizeof(bhkCharRigidBodyController) == 0x8A0);
}
