#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbSequenceStringData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSequenceStringData };
		static constexpr auto VTABLE{ VTABLE::hkbSequenceStringData };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkbSequenceStringData) == 0x30);
}
