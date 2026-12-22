#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpDestructionShapeProperties :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpDestructionShapeProperties };
		static constexpr auto VTABLE{ VTABLE::hknpDestructionShapeProperties };

		// members
		std::uint8_t unk10[0x50];  // 10
	};
	static_assert(sizeof(hknpDestructionShapeProperties) == 0x60);
}
