#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbVariableValueSet :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbVariableValueSet };
		static constexpr auto VTABLE{ VTABLE::hkbVariableValueSet };

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(hkbVariableValueSet) == 0x40);
}
