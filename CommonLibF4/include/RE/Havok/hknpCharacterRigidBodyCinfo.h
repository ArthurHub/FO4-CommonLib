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

	/**
	 * A hknpCharacterRigidBodyCinfo of the engine's. It adds no fields to hknpCharacterRigidBodyCinfo.
	 */
	struct __declspec(novtable) bhkCharacterRigidBodyCinfo :
		public hknpCharacterRigidBodyCinfo  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharacterRigidBodyCinfo };
		static constexpr auto VTABLE{ VTABLE::bhkCharacterRigidBodyCinfo };
	};
	static_assert(sizeof(bhkCharacterRigidBodyCinfo) == 0xA0);
}
