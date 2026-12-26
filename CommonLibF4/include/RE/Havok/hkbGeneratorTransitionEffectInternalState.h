#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkbTransitionEffect.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbGeneratorTransitionEffectInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbGeneratorTransitionEffectInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbGeneratorTransitionEffectInternalState };

		// members
		float                                                               timeInTransition;               // 10
		float                                                               duration;                       // 14
		float                                                               effectiveBlendInDuration;       // 18
		float                                                               effectiveBlendOutDuration;      // 1C
		hkEnum<hkbGeneratorTransitionEffect::ToGeneratorState, std::int8_t> toGeneratorState;               // 20
		hkBool                                                              echoTransitionGenerator;        // 21
		hkEnum<hkbTransitionEffect::SelfTransitionMode, std::int8_t>        toGeneratorSelfTransitionMode;  // 22
		hkBool                                                              justActivated;                  // 23
		hkBool                                                              updateActiveNodes;              // 24
		hkEnum<hkbGeneratorTransitionEffect::Stage, std::int8_t>            stage;                          // 25
	};
	static_assert(sizeof(hkbGeneratorTransitionEffectInternalState) == 0x28);
}
