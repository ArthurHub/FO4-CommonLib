#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclAntiPinchConstraintInstanceData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclAntiPinchConstraintInstanceData };
		static constexpr auto VTABLE{ VTABLE::hclAntiPinchConstraintInstanceData };

		// members
		std::uint8_t unk10[0x38];  // 10
	};
	static_assert(sizeof(hclAntiPinchConstraintInstanceData) == 0x48);
}
