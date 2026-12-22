#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkcdPlanarCsgOperand :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdPlanarCsgOperand };
		static constexpr auto VTABLE{ VTABLE::hkcdPlanarCsgOperand };

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(hkcdPlanarCsgOperand) == 0x40);
}
