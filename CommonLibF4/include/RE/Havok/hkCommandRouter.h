#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkCommandRouter :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkCommandRouter };
		static constexpr auto VTABLE{ VTABLE::hkCommandRouter };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hkCommandRouter) == 0x28);
}
