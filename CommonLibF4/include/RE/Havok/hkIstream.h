#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkStreamReader;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkIstream :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkIstream };
		static constexpr auto VTABLE{ VTABLE::hkIstream };

		// members
		hkStreamReader* streamReader;  // 10 - a counted reference
	};
	static_assert(sizeof(hkIstream) == 0x18);
}
