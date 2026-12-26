#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	struct __declspec(novtable) hkMonitorStreamColorTable :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMonitorStreamColorTable };
		static constexpr auto VTABLE{ VTABLE::hkMonitorStreamColorTable };

		struct ColorPair
		{
		public:
			// members
			hkStringPtr   colorName;  // 00
			std::uint32_t color;      // 08
		};
		static_assert(sizeof(ColorPair) == 0x10);

		// members
		hkArray<ColorPair> colorPairs;    // 10
		std::uint32_t      defaultColor;  // 20
	};
	static_assert(sizeof(hkMonitorStreamColorTable) == 0x28);
}
