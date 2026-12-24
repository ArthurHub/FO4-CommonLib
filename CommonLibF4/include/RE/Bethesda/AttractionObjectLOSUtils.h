#pragma once

#include "RE/NetImmerse/NiRefObject.h"

namespace RE::AttractionObjectLOSUtils
{
	/**
	 * A cached line-of-sight answer of the attraction-object check (made only there, 1.10.163 1348240, 1.10.984
	 * 2214844): two dwords from the query, a time -FLT_MAX until it is checked, a word cleared.
	 */
	class __declspec(novtable) CacheEntry :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AttractionObjectLOSUtils__CacheEntry };
		static constexpr auto VTABLE{ VTABLE::AttractionObjectLOSUtils__CacheEntry };

		// members
		std::uint32_t unk10;  // 10
		std::uint32_t unk14;  // 14
		float         unk18;  // 18 - -FLT_MAX when made
		std::uint16_t unk1C;  // 1C
	};
	static_assert(sizeof(CacheEntry) == 0x20);
}
