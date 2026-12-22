#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbMirroredSkeletonInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbMirroredSkeletonInfo };
		static constexpr auto VTABLE{ VTABLE::hkbMirroredSkeletonInfo };

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(hkbMirroredSkeletonInfo) == 0x40);
}
