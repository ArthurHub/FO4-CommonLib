#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hknpCharacterState;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hknpCharacterStateManager :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCharacterStateManager };
		static constexpr auto VTABLE{ VTABLE::hknpCharacterStateManager };

		// members
		hknpCharacterState* states[11];  // 10 - by hknpCharacterStateType, a reference to each
	};
	static_assert(sizeof(hknpCharacterStateManager) == 0x68);
}
