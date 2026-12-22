#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbComputeRotationToTargetModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbComputeRotationToTargetModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbComputeRotationToTargetModifierInternalState };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkbComputeRotationToTargetModifierInternalState) == 0x20);
}
