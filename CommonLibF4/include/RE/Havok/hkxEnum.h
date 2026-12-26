#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkxEnum :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxEnum };
		static constexpr auto VTABLE{ VTABLE::hkxEnum };

		struct Item
		{
		public:
			// members
			std::int32_t value;  // 00
			hkStringPtr  name;   // 08
		};
		static_assert(sizeof(Item) == 0x10);

		// members
		hkArray<Item> items;  // 10
	};
	static_assert(sizeof(hkxEnum) == 0x20);
}
