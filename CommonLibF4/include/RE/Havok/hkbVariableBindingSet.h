#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbVariableBindingSet :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbVariableBindingSet };
		static constexpr auto VTABLE{ VTABLE::hkbVariableBindingSet };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hkbVariableBindingSet) == 0x28);
}
