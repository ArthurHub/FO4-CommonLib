#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkbEventBase.h"

namespace RE
{
	struct hkbClipTrigger
	{
	public:
		// members
		float            localTime;            // 00
		hkbEventProperty event;                // 08
		hkBool           relativeToEndOfClip;  // 18
		hkBool           acyclic;              // 19
		hkBool           isAnnotation;         // 1A
	};
	static_assert(sizeof(hkbClipTrigger) == 0x20);
}
