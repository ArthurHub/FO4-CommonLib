#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkxSparselyAnimatedBool :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxSparselyAnimatedBool };
		static constexpr auto VTABLE{ VTABLE::hkxSparselyAnimatedBool };

		// members
		hkArray<hkBool> bools;  // 10
		hkArray<float>  times;  // 20
	};
	static_assert(sizeof(hkxSparselyAnimatedBool) == 0x30);
}
