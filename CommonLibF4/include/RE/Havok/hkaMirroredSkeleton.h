#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkaMirroredSkeleton :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaMirroredSkeleton };
		static constexpr auto VTABLE{ VTABLE::hkaMirroredSkeleton };

		// members
		std::uint8_t unk10[0x58];  // 10
	};
	static_assert(sizeof(hkaMirroredSkeleton) == 0x68);
}
