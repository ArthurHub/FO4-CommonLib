#pragma once

#include "RE/Havok/hkArray.h"

namespace RE
{
	class hkReferencedObject;

	class hkRefCountedProperties
	{
	public:
		enum class ReferenceCountHandling : std::int32_t
		{
			kIncrement = 0,
			kIgnore = 1
		};

		struct Entry
		{
		public:
			// members
			hkReferencedObject* object;  // 00
			std::uint16_t       key;     // 08
			std::uint16_t       flags;   // 0A
		};
		static_assert(sizeof(Entry) == 0x10);

		// members
		hkArray<Entry> entries;  // 00
	};
	static_assert(sizeof(hkRefCountedProperties) == 0x10);
}
