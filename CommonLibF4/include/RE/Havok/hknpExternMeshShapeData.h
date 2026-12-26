#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkcdSimdTree.h"
#include "RE/Havok/hkcdStaticTree.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	struct __declspec(novtable) hknpExternMeshShapeData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpExternMeshShapeData };
		static constexpr auto VTABLE{ VTABLE::hknpExternMeshShapeData };

		// members
		hkcdStaticTree::DefaultTreeStorage6 aabbTree;      // 10
		hkcdSimdTree                        simdTree;      // 40
		void*                               buildContext;  // 58
	};
	static_assert(sizeof(hknpExternMeshShapeData) == 0x60);
}
