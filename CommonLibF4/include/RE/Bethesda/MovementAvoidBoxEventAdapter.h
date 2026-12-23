#pragma once

#include "RE/Bethesda/BSTEvent.h"

namespace RE
{
	/**
	 * A BSTEventSink of the engine's. It adds no fields to BSTEventSink<PositionPlayerEvent>.
	 */
	class __declspec(novtable) MovementAvoidBoxEventAdapter :
		public BSTEventSink<PositionPlayerEvent>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementAvoidBoxEventAdapter };
		static constexpr auto VTABLE{ VTABLE::MovementAvoidBoxEventAdapter };
	};
	static_assert(sizeof(MovementAvoidBoxEventAdapter) == 0x8);
}
