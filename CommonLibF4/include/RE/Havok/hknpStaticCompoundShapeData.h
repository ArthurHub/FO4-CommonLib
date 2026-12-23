#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hknpStaticCompoundShapeData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpStaticCompoundShapeData };
		static constexpr auto VTABLE{ VTABLE::hknpStaticCompoundShapeData };

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(hknpStaticCompoundShapeData) == 0x40);
}
