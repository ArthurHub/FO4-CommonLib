#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkbNode.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbManualSelectorGeneratorInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbManualSelectorGeneratorInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbManualSelectorGeneratorInternalState };

		// members
		std::int16_t                                   currentGeneratorIndex;     // 10
		std::int16_t                                   generatorIndexAtActivate;  // 12
		hkArray<hkbStateMachine::ActiveTransitionInfo> activeTransitions;         // 18
	};
	static_assert(sizeof(hkbManualSelectorGeneratorInternalState) == 0x28);
}
