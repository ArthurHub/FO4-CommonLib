#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkbGeneratorSyncInfo.h"
#include "RE/Havok/hkbNode.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbExtrapolatingTransitionEffectInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbExtrapolatingTransitionEffectInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbExtrapolatingTransitionEffectInternalState };

		// members
		hkbGeneratorSyncInfo      fromGeneratorSyncInfo;       // 10
		hkbGeneratorPartitionInfo fromGeneratorPartitionInfo;  // B8
		hkQsTransformf            worldFromModel;              // E0
		hkQsTransformf            motion;                      // 110
		hkArray<hkQsTransformf>   pose;                        // 140
		hkArray<hkQsTransformf>   additivePose;                // 150
		hkArray<float>            boneWeights;                 // 160
		float                     toGeneratorDuration;         // 170
		hkBool                    isFromGeneratorActive;       // 174
		hkBool                    gotPose;                     // 175
		hkBool                    gotAdditivePose;             // 176
	};
	static_assert(sizeof(hkbExtrapolatingTransitionEffectInternalState) == 0x180);
}
