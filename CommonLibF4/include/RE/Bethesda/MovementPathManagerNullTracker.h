#pragma once

#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/IMovementAgentDataTracker.h"

namespace RE
{
	/**
	 * A IMovementPathManagerDataTracker of the engine's. It adds no fields to IMovementPathManagerDataTracker.
	 */
	class __declspec(novtable) MovementPathManagerNullTracker :
		public IMovementPathManagerDataTracker,                      // 00
		public BSTSingletonImplicit<MovementPathManagerNullTracker>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPathManagerNullTracker };
		static constexpr auto VTABLE{ VTABLE::MovementPathManagerNullTracker };
	};
	static_assert(sizeof(MovementPathManagerNullTracker) == 0x8);
}
