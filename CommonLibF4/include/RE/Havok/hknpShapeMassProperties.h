#pragma once

#include "RE/Havok/hkMassProperties.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	struct __declspec(novtable) hknpShapeMassProperties :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpShapeMassProperties };
		static constexpr auto VTABLE{ VTABLE::hknpShapeMassProperties };

		// members
		alignas(0x8) hkCompressedMassProperties compressedMassProperties;  // 10
	};
	static_assert(sizeof(hknpShapeMassProperties) == 0x30);
}
