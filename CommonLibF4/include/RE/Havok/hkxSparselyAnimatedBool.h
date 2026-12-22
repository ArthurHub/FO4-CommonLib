#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkxSparselyAnimatedBool :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxSparselyAnimatedBool };
		static constexpr auto VTABLE{ VTABLE::hkxSparselyAnimatedBool };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkxSparselyAnimatedBool) == 0x30);
}
