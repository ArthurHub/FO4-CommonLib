#pragma once

#include "RE/Bethesda/BSTEvent.h"

namespace RE
{
	/**
	 * A BSTEventSink of the engine's. It adds no fields to BSTEventSink<TESSleepStartEvent>.
	 */
	class __declspec(novtable) PlayerSleepWaitMovementControllerAdapter :
		public BSTEventSink<TESSleepStartEvent>,  // 00
		public BSTEventSink<TESSleepStopEvent>,   // 08
		public BSTEventSink<TESWaitStartEvent>,   // 10
		public BSTEventSink<TESWaitStopEvent>,    // 18
		public BSTEventSink<PositionPlayerEvent>  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::PlayerSleepWaitMovementControllerAdapter };
		static constexpr auto VTABLE{ VTABLE::PlayerSleepWaitMovementControllerAdapter };
	};
	static_assert(sizeof(PlayerSleepWaitMovementControllerAdapter) == 0x28);
}
