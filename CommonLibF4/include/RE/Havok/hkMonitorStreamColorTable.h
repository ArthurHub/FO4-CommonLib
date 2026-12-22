#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hkMonitorStreamColorTable :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMonitorStreamColorTable };
		static constexpr auto VTABLE{ VTABLE::hkMonitorStreamColorTable };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hkMonitorStreamColorTable) == 0x28);
}
