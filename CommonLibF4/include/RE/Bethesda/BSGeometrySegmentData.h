#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSGeometrySegmentData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSGeometrySegmentData };
		static constexpr auto VTABLE{ VTABLE::BSGeometrySegmentData };

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint8_t unk10[0x38];  // VR 10
#else
		std::uint8_t unk10[0x30];  // 10
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSGeometrySegmentData) == 0x48);
#else
	static_assert(sizeof(BSGeometrySegmentData) == 0x40);
#endif
}
