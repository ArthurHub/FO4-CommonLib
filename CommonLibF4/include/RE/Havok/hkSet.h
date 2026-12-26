#pragma once

#include "RE/Havok/hkArray.h"

namespace RE
{
	/**
	 * Havok's hash set.
	 */
	template <class Key>
	class hkSet
	{
	public:
		// members
		hkArray<Key> elem;      // 00
		std::int32_t numElems;  // 10
	};
	static_assert(sizeof(hkSet<std::uint32_t>) == 0x18);
}
