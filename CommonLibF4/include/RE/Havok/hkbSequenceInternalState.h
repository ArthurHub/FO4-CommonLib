#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbSequenceInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSequenceInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbSequenceInternalState };

		// members
		std::uint8_t unk10[0x48];  // 10
	};
	static_assert(sizeof(hkbSequenceInternalState) == 0x58);
}
