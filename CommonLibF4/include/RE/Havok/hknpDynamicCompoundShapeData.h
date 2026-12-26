#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkcdDynamicTree.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	struct __declspec(novtable) hknpDynamicCompoundShapeData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpDynamicCompoundShapeData };
		static constexpr auto VTABLE{ VTABLE::hknpDynamicCompoundShapeData };

		// members
		hkcdDynamicTree::DefaultTree32Storage aabbTree;  // 10
	};
	static_assert(sizeof(hknpDynamicCompoundShapeData) == 0x38);
}
