#pragma once

namespace RE
{
	struct hkbCharacterControllerModifierControlData
	{
	public:
		// members
		float verticalGain;             // 00 - default 1
		float horizontalCatchUpGain;    // 04 - default 1
		float maxVerticalSeparation;    // 08
		float maxHorizontalSeparation;  // 0C
	};
	static_assert(sizeof(hkbCharacterControllerModifierControlData) == 0x10);
}
