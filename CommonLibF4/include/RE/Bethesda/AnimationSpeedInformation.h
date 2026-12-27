#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	class AnimationSpeedContour;

	/**
	 * How fast an animation graph's movement states carry the character.
	 */
	class AnimationSpeedInformation
	{
	public:
		static constexpr auto RTTI{ RTTI::AnimationSpeedInformation };

		// members
		BSTHashMap<BSFixedString, BSTSmartPointer<AnimationSpeedContour>> contours;  // 00 - by the name of the state machine
	};
	static_assert(sizeof(AnimationSpeedInformation) == 0x30);
}
