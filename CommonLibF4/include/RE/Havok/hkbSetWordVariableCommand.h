#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbSetWordVariableCommand :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSetWordVariableCommand };
		static constexpr auto VTABLE{ VTABLE::hkbSetWordVariableCommand };

		// members
		std::uint8_t unk10[0x40];  // 10
	};
	static_assert(sizeof(hkbSetWordVariableCommand) == 0x50);
}
