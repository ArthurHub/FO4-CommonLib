#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbReferencedGeneratorSyncInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbReferencedGeneratorSyncInfo };
		static constexpr auto VTABLE{ VTABLE::hkbReferencedGeneratorSyncInfo };

		// members
		std::uint8_t unk10[0xA8];  // 10
	};
	static_assert(sizeof(hkbReferencedGeneratorSyncInfo) == 0xB8);
}
