#pragma once

#include "RE/Bethesda/BSPathing.h"
#include "RE/Bethesda/IPathFollowerAction.h"

namespace RE
{
	/**
	 * A MovementMessageDoor of the engine's. It adds no fields to MovementMessageDoor.
	 */
	class __declspec(novtable) MovementMessageActivateDoor :
		public MovementMessageDoor,  // 00
		public IPathFollowerAction   // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementMessageActivateDoor };
		static constexpr auto VTABLE{ VTABLE::MovementMessageActivateDoor };
	};
	static_assert(sizeof(MovementMessageActivateDoor) == 0x20);
}
