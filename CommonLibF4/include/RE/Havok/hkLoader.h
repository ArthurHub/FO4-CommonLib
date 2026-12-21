#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class __declspec(novtable) hkLoader :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkLoader };
		static constexpr auto VTABLE{ VTABLE::hkLoader };

		// members
		hkArray<void*> unk10;  // 10
	};
	static_assert(sizeof(hkLoader) == 0x20);
}
