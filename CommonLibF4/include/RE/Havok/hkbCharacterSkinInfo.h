#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbCharacterSkinInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterSkinInfo };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterSkinInfo };

		// members
		std::uint64_t          characterId;      // 10
		hkArray<std::uint64_t> deformableSkins;  // 18
		hkArray<std::uint64_t> rigidSkins;       // 28
	};
	static_assert(sizeof(hkbCharacterSkinInfo) == 0x38);
}
