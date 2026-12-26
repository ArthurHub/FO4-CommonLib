#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbEventRaisedInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEventRaisedInfo };
		static constexpr auto VTABLE{ VTABLE::hkbEventRaisedInfo };

		// members
		std::uint64_t characterId;  // 10
		hkStringPtr   eventName;    // 18
		hkBool        raisedBySdk;  // 20
		std::int32_t  senderId;     // 24
		std::int32_t  padding;      // 28
	};
	static_assert(sizeof(hkbEventRaisedInfo) == 0x30);
}
