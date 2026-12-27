#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	class BSFaceGenModelMeshData;

	/**
	 * A NiRefObject of the engine's.
	 */
	class __declspec(novtable) BSFaceGenModel :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFaceGenModel };
		static constexpr auto VTABLE{ VTABLE::BSFaceGenModel };

		// members
		BSFaceGenModelMeshData* meshData;  // 10 - counted
		BSNonReentrantSpinLock  meshLock;  // 18
	};
	static_assert(sizeof(BSFaceGenModel) == 0x20);
}
