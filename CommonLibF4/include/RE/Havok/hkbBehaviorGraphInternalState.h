#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbBehaviorGraphInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBehaviorGraphInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbBehaviorGraphInternalState };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hkbBehaviorGraphInternalState) == 0x28);
}
