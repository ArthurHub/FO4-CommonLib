#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hknpDynamicCompoundShapeData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpDynamicCompoundShapeData };
		static constexpr auto VTABLE{ VTABLE::hknpDynamicCompoundShapeData };

		// members
		std::uint8_t unk10[0x28];  // 10
	};
	static_assert(sizeof(hknpDynamicCompoundShapeData) == 0x38);
}
