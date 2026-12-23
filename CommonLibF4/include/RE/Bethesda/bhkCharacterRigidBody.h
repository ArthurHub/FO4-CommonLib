#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) bhkCharacterRigidBody :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharacterRigidBody };
		static constexpr auto VTABLE{ VTABLE::bhkCharacterRigidBody };
		static constexpr auto Ni_RTTI{ Ni_RTTI::bhkCharacterRigidBody };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(bhkCharacterRigidBody) == 0x18);
}
