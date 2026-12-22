#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkaFootPlacementIkSolver :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaFootPlacementIkSolver };
		static constexpr auto VTABLE{ VTABLE::hkaFootPlacementIkSolver };

		// members
		std::uint8_t unk10[0xE0];  // 10
	};
	static_assert(sizeof(hkaFootPlacementIkSolver) == 0xF0);
}
