#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpCharacterStateManager :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCharacterStateManager };
		static constexpr auto VTABLE{ VTABLE::hknpCharacterStateManager };

		// members
		std::uint8_t unk10[0x58];  // 10
	};
	static_assert(sizeof(hknpCharacterStateManager) == 0x68);
}
