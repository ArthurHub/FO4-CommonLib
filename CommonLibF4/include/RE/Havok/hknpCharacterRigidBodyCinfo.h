#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hknpCharacterRigidBodyCinfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCharacterRigidBodyCinfo };
		static constexpr auto VTABLE{ VTABLE::hknpCharacterRigidBodyCinfo };

		// members
		std::uint8_t unk10[0x90];  // 10
	};
	static_assert(sizeof(hknpCharacterRigidBodyCinfo) == 0xA0);
}
