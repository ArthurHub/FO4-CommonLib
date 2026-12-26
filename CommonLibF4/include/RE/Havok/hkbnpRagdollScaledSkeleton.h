#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbnpRagdollScaledSkeleton :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbnpRagdollScaledSkeleton };
		static constexpr auto VTABLE{ VTABLE::hkbnpRagdollScaledSkeleton };

		// members
		float         scale;  // 10
		std::uint32_t pad14;  // 14
	};
	static_assert(sizeof(hkbnpRagdollScaledSkeleton) == 0x18);
}
