#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbComputeRotationFromAxisAngleModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbComputeRotationFromAxisAngleModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbComputeRotationFromAxisAngleModifierInternalState };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkbComputeRotationFromAxisAngleModifierInternalState) == 0x20);
}
