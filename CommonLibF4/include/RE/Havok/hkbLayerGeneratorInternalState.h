#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbLayerGeneratorInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbLayerGeneratorInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbLayerGeneratorInternalState };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkbLayerGeneratorInternalState) == 0x30);
}
