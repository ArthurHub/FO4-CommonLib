#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hknpRefWorldCinfo;
	struct hknpPhysicsSystemData;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hknpPhysicsSceneData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpPhysicsSceneData };
		static constexpr auto VTABLE{ VTABLE::hknpPhysicsSceneData };

		// members
		hkArray<hknpPhysicsSystemData*> systemDatas;  // 10
		hkRefPtr<hknpRefWorldCinfo>     worldCinfo;   // 20
	};
	static_assert(sizeof(hknpPhysicsSceneData) == 0x28);
}
