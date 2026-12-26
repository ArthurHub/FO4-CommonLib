#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkcdStaticTree.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	struct __declspec(novtable) hknpStaticCompoundShapeData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpStaticCompoundShapeData };
		static constexpr auto VTABLE{ VTABLE::hknpStaticCompoundShapeData };

		// members
		hkcdStaticTree::DefaultTreeStorage6 aabbTree;  // 10
	};
	static_assert(sizeof(hknpStaticCompoundShapeData) == 0x40);
}
