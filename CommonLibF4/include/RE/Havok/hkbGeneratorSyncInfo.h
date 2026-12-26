#pragma once

#include "RE/Havok/hkBaseTypes.h"

namespace RE
{
	class hkbGeneratorSyncInfo
	{
	public:
		struct SyncPoint
		{
		public:
			// members
			std::int32_t id;    // 00
			float        time;  // 04
		};
		static_assert(sizeof(SyncPoint) == 0x8);

		struct ActiveInterval
		{
		public:
			// members
			SyncPoint syncPoints[2];  // 00
			float     fraction;       // 10
		};
		static_assert(sizeof(ActiveInterval) == 0x14);

		// members
		SyncPoint      syncPoints[16];       // 00
		float          duration;             // 80
		float          localTime;            // 84
		float          playbackSpeed;        // 88
		std::int8_t    numSyncPoints;        // 8C
		hkBool         isCyclic;             // 8D
		hkBool         isMirrored;           // 8E
		hkBool         isAdditive;           // 8F
		ActiveInterval activeInterval;       // 90
		float          nativePlaybackSpeed;  // A4
	};
	static_assert(sizeof(hkbGeneratorSyncInfo) == 0xA8);
}
