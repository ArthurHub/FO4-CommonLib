#pragma once

#include "RE/Bethesda/bhkCharacterController.h"
#include "RE/Bethesda/bhkCharacterRigidBody.h"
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
		bhkCharacterRigidBody characterRigidBody;  // 460 - made in place
		std::uint8_t          unk478[0x428];       // 478
	};
	static_assert(sizeof(bhkCharRigidBodyController) == 0x8A0);
}
