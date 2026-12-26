#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkbGeneratorSyncInfo.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbReferencedGeneratorSyncInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbReferencedGeneratorSyncInfo };
		static constexpr auto VTABLE{ VTABLE::hkbReferencedGeneratorSyncInfo };

		// members
		hkbGeneratorSyncInfo syncInfo;  // 10
	};
	static_assert(sizeof(hkbReferencedGeneratorSyncInfo) == 0xB8);
}
