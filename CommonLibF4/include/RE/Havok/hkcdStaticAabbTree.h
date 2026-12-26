#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkcdStaticTree.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkcdStaticAabbTree :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdStaticAabbTree };
		static constexpr auto VTABLE{ VTABLE::hkcdStaticAabbTree };

		// members
		hkBool                               shouldDeleteTree;  // 10
		hkcdStaticTree::DefaultTreeStorage6* treePtr;           // 18
	};
	static_assert(sizeof(hkcdStaticAabbTree) == 0x20);
}
