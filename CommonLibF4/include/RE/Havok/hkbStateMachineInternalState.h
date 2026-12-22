#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbStateMachineInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbStateMachineInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbStateMachineInternalState };

		// members
		std::uint8_t unk10[0x58];  // 10
	};
	static_assert(sizeof(hkbStateMachineInternalState) == 0x68);
}
