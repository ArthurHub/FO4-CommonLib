#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbnpRagdollSkeletonRemapData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbnpRagdollSkeletonRemapData };
		static constexpr auto VTABLE{ VTABLE::hkbnpRagdollSkeletonRemapData };

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(hkbnpRagdollSkeletonRemapData) == 0x40);
}
