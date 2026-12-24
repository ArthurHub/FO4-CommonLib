#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkTypeManager :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTypeManager };
		static constexpr auto VTABLE{ VTABLE::hkTypeManager };

		// members
		std::uint8_t unk10[0xF0];  // 10
	};
	static_assert(sizeof(hkTypeManager) == 0x100);
}
