#pragma once

namespace RE
{
	struct hkbFootIkGains
	{
	public:
		// members
		float onOffGain;                   // 00 - default 0.2
		float groundAscendingGain;         // 04 - default 1
		float groundDescendingGain;        // 08 - default 1
		float footPlantedGain;             // 0C - default 1
		float footRaisedGain;              // 10 - default 1
		float footLockingGain;             // 14 - default 1
		float worldFromModelFeedbackGain;  // 18
		float errorUpDownBias;             // 1C - default 1
		float alignWorldFromModelGain;     // 20
		float hipOrientationGain;          // 24
		float maxKneeAngleDifference;      // 28
		float ankleOrientationGain;        // 2C - default 0.5
	};
	static_assert(sizeof(hkbFootIkGains) == 0x30);

	struct hkbFootIkControlData
	{
	public:
		// members
		alignas(0x10) hkbFootIkGains gains;  // 00
		float enabled[8];                    // 30
	};
	static_assert(sizeof(hkbFootIkControlData) == 0x50);
}
