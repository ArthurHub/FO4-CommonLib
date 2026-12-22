#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbDockingDriver :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbDockingDriver };
		static constexpr auto VTABLE{ VTABLE::hkbDockingDriver };

		// members
		std::uint8_t unk10[0x110];  // 10
	};
	static_assert(sizeof(hkbDockingDriver) == 0x120);
}
