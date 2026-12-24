#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbProjectAssetManager :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbProjectAssetManager };
		static constexpr auto VTABLE{ VTABLE::hkbProjectAssetManager };

		// members
		std::uint8_t unk10[0xA0];  // 10
	};
	static_assert(sizeof(hkbProjectAssetManager) == 0xB0);
}
