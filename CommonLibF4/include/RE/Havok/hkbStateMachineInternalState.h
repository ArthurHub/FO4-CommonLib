#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkbNode.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbStateMachineInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbStateMachineInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbStateMachineInternalState };

		// members
		hkArray<hkbStateMachine::ActiveTransitionInfo>  activeTransitions;                // 10
		hkArray<std::uint8_t>                           transitionFlags;                  // 20
		hkArray<std::uint8_t>                           wildcardTransitionFlags;          // 30
		hkArray<hkbStateMachine::DelayedTransitionInfo> delayedTransitions;               // 40
		float                                           timeInState;                      // 50
		float                                           lastLocalTime;                    // 54
		std::int32_t                                    currentStateId;                   // 58
		std::int32_t                                    previousStateId;                  // 5C
		std::int32_t                                    nextStartStateIndexOverride;      // 60
		hkBool                                          stateOrTransitionChanged;         // 64
		hkBool                                          echoNextUpdate;                   // 65
		hkBool                                          hasEventlessWildcardTransitions;  // 66
	};
	static_assert(sizeof(hkbStateMachineInternalState) == 0x68);
}
