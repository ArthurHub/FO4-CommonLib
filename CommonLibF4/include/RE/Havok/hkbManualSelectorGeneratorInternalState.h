#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbManualSelectorGeneratorInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbManualSelectorGeneratorInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbManualSelectorGeneratorInternalState };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hkbManualSelectorGeneratorInternalState) == 0x28);
}
