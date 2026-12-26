#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hclClothData;
	class hclCollidable;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	struct __declspec(novtable) hclClothContainer :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclClothContainer };
		static constexpr auto VTABLE{ VTABLE::hclClothContainer };

		// members
		hkArray<hclCollidable*> collidables;  // 10
		hkArray<hclClothData*>  clothDatas;   // 20
	};
	static_assert(sizeof(hclClothContainer) == 0x30);
}
