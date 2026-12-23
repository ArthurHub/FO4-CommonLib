#pragma once

#include "RE/Bethesda/BSTEvent.h"

namespace RE
{
	/**
	 * A BSTEventSink of the engine's. It adds no fields to BSTEventSink<PositionPlayerEvent>.
	 */
	class __declspec(novtable) PathManagerPositionPlayerAdapter :
		public BSTEventSink<PositionPlayerEvent>,  // 00
		public BSTEventSink<TESSleepStartEvent>,   // 08
		public BSTEventSink<TESSleepStopEvent>,    // 10
		public BSTEventSink<TESWaitStartEvent>,    // 18
		public BSTEventSink<TESWaitStopEvent>      // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::PathManagerPositionPlayerAdapter };
		static constexpr auto VTABLE{ VTABLE::PathManagerPositionPlayerAdapter };
	};
	static_assert(sizeof(PathManagerPositionPlayerAdapter) == 0x28);
}
