#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbBehaviorGraphInternalStateInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBehaviorGraphInternalStateInfo };
		static constexpr auto VTABLE{ VTABLE::hkbBehaviorGraphInternalStateInfo };

		// members
		std::uint8_t unk10[0x40];  // 10
	};
	static_assert(sizeof(hkbBehaviorGraphInternalStateInfo) == 0x50);
}
