#pragma once

#include "RE/Bethesda/BSTEvent.h"

namespace RE
{
	/**
	 * A BSTEventSink of the engine's. It adds no fields to BSTEventSink<TESOpenCloseEvent>.
	 */
	class __declspec(novtable) DoorObstacleAdapter :
		public BSTEventSink<TESOpenCloseEvent>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DoorObstacleAdapter };
		static constexpr auto VTABLE{ VTABLE::DoorObstacleAdapter };
	};
	static_assert(sizeof(DoorObstacleAdapter) == 0x8);
}
