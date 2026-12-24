#pragma once

#include "RE/Bethesda/bhkCharacterController.h"
#include "RE/Havok/hknpCharacterRigidBodyListener.h"

namespace RE
{
	/**
	 * A bhkCharacterController of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) bhkCharRigidBodyController :
		public bhkCharacterController,         // 00
		public hknpCharacterRigidBodyListener  // 450
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharRigidBodyController };
		static constexpr auto VTABLE{ VTABLE::bhkCharRigidBodyController };

		// members
		std::uint8_t unk460[0x440];  // 460
	};
	static_assert(sizeof(bhkCharRigidBodyController) == 0x8A0);
}
