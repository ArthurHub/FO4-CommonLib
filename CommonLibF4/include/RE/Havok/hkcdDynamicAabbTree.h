#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkcdDynamicTree.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkcdDynamicAabbTree :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdDynamicAabbTree };
		static constexpr auto VTABLE{ VTABLE::hkcdDynamicAabbTree };

		// members
		hkBool                                 shouldDeleteTree;  // 10
		hkcdDynamicTree::DefaultTree48Storage* treePtr;           // 18
	};
	static_assert(sizeof(hkcdDynamicAabbTree) == 0x20);
}
