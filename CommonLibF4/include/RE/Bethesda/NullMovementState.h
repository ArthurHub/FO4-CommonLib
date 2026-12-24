#pragma once

#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/IMovementInterface.h"

namespace RE
{
	/**
	 * A IMovementState of the engine's. It adds no fields to IMovementState.
	 */
	struct __declspec(novtable) NullMovementState :
		public IMovementState,                          // 00
		public BSTSingletonImplicit<NullMovementState>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::NullMovementState };
		static constexpr auto VTABLE{ VTABLE::NullMovementState };
	};
	static_assert(sizeof(NullMovementState) == 0x8);
}
