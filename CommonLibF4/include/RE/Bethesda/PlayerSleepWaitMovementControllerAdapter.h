#pragma once

#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/IMovementControllerNPCFunctor.h"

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

		class SwitchToLoadedSetControllerFunctor;
		struct SwitchToUnloadedSetControllerFunctor;
	};
	static_assert(sizeof(PlayerSleepWaitMovementControllerAdapter) == 0x28);

	/**
	 * A IMovementControllerNPCFunctor of the engine's. It adds no fields to IMovementControllerNPCFunctor.
	 */
	struct __declspec(novtable) PlayerSleepWaitMovementControllerAdapter::SwitchToUnloadedSetControllerFunctor :
		public IMovementControllerNPCFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PlayerSleepWaitMovementControllerAdapter__SwitchToUnloadedSetControllerFunctor };
		static constexpr auto VTABLE{ VTABLE::PlayerSleepWaitMovementControllerAdapter__SwitchToUnloadedSetControllerFunctor };
	};
	static_assert(sizeof(PlayerSleepWaitMovementControllerAdapter::SwitchToUnloadedSetControllerFunctor) == 0x8);

	/**
	 * A class of the engine's. It has no fields.
	 */
	class __declspec(novtable) PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSetControllerFunctor
	{
	public:
		static constexpr auto RTTI{ RTTI::PlayerSleepWaitMovementControllerAdapter__SwitchToLoadedSetControllerFunctor };
		static constexpr auto VTABLE{ VTABLE::PlayerSleepWaitMovementControllerAdapter__SwitchToLoadedSetControllerFunctor };

		// add
		virtual bool operator()(ActorHandle a_value);  // 00 - operator
	};
	static_assert(sizeof(PlayerSleepWaitMovementControllerAdapter::SwitchToLoadedSetControllerFunctor) == 0x8);
}
