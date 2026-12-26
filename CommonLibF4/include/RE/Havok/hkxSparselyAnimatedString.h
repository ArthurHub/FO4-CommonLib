#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkxSparselyAnimatedString :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxSparselyAnimatedString };
		static constexpr auto VTABLE{ VTABLE::hkxSparselyAnimatedString };

		// members
		hkArray<hkStringPtr> strings;  // 10
		hkArray<float>       times;    // 20
	};
	static_assert(sizeof(hkxSparselyAnimatedString) == 0x30);
}
