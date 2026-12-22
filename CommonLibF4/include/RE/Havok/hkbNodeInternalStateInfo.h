#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbNodeInternalStateInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbNodeInternalStateInfo };
		static constexpr auto VTABLE{ VTABLE::hkbNodeInternalStateInfo };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkbNodeInternalStateInfo) == 0x30);
}
