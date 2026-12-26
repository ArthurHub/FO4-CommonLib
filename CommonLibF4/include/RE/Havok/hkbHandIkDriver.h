#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbHandIkDriver :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbHandIkDriver };
		static constexpr auto VTABLE{ VTABLE::hkbHandIkDriver };

		// members
		hkArray<std::byte> internalHandData;  // 10 - what the driver keeps for each hand
		bool               isSetUp;           // 20 - Reset clears it
		std::uint8_t       pad21[7];          // 21
	};
	static_assert(sizeof(hkbHandIkDriver) == 0x28);
}
