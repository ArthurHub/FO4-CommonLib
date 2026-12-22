#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkaNpRagdollPenetrationDetector :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaNpRagdollPenetrationDetector };
		static constexpr auto VTABLE{ VTABLE::hkaNpRagdollPenetrationDetector };

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(hkaNpRagdollPenetrationDetector) == 0x40);
}
