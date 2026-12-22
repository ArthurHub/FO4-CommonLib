#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbCharacterSkinInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterSkinInfo };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterSkinInfo };

		// members
		std::uint8_t unk10[0x28];  // 10
	};
	static_assert(sizeof(hkbCharacterSkinInfo) == 0x38);
}
