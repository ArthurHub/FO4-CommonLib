#pragma once

#include "RE/Havok/hkBaseTypes.h"

namespace RE
{
	struct hkbAiControlControlDataBlendable
	{
	public:
		// members
		float desiredSpeed;  // 00 - default 5
		float maximumSpeed;  // 04 - default 5
	};
	static_assert(sizeof(hkbAiControlControlDataBlendable) == 0x8);

	struct hkbAiControlControlDataNonBlendable
	{
	public:
		// members
		hkBool       canControl;  // 00 - default true
		std::uint8_t padding[3];  // 01
	};
	static_assert(sizeof(hkbAiControlControlDataNonBlendable) == 0x4);

	struct hkbAiControlControlData
	{
	public:
		// members
		hkbAiControlControlDataBlendable    blendable;     // 00
		hkbAiControlControlDataNonBlendable nonBlendable;  // 08
	};
	static_assert(sizeof(hkbAiControlControlData) == 0xC);
}
