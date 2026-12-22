#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbBlenderGeneratorInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBlenderGeneratorInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbBlenderGeneratorInternalState };

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(hkbBlenderGeneratorInternalState) == 0x40);
}
