#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkaFootstepAnalysisInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaFootstepAnalysisInfo };
		static constexpr auto VTABLE{ VTABLE::hkaFootstepAnalysisInfo };

		// members
		hkArray<char>  name;          // 10
		hkArray<char>  nameStrike;    // 20
		hkArray<char>  nameLift;      // 30
		hkArray<char>  nameLock;      // 40
		hkArray<char>  nameUnlock;    // 50
		hkArray<float> minPos;        // 60
		hkArray<float> maxPos;        // 70
		hkArray<float> minVel;        // 80
		hkArray<float> maxVel;        // 90
		hkArray<float> allBonesDown;  // A0
		hkArray<float> anyBonesDown;  // B0
		float          posTol;        // C0
		float          velTol;        // C4
		float          duration;      // C8
	};
	static_assert(sizeof(hkaFootstepAnalysisInfo) == 0xD0);
}
