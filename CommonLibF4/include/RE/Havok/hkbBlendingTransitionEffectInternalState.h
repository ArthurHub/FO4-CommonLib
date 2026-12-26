#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hkbTransitionEffect.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbBlendingTransitionEffectInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBlendingTransitionEffectInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbBlendingTransitionEffectInternalState };

		// members
		hkVector4f                                                   fromPos;                               // 10
		hkQuaternionf                                                fromRot;                               // 20
		hkVector4f                                                   toPos;                                 // 30
		hkQuaternionf                                                toRot;                                 // 40
		hkVector4f                                                   lastPos;                               // 50
		hkQuaternionf                                                lastRot;                               // 60
		hkArray<hkQsTransformf>                                      characterPoseAtBeginningOfTransition;  // 70
		float                                                        timeRemaining;                         // 80
		float                                                        timeInTransition;                      // 84
		hkEnum<hkbTransitionEffect::SelfTransitionMode, std::int8_t> toGeneratorSelfTranstitionMode;        // 88
		hkBool                                                       initializeCharacterPose;               // 89
		hkBool                                                       alignThisFrame;                        // 8A
		hkBool                                                       alignmentFinished;                     // 8B
	};
	static_assert(sizeof(hkbBlendingTransitionEffectInternalState) == 0x90);
}
