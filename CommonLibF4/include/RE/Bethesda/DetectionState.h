#pragma once

#include "RE/Bethesda/AITimeStamp.h"
#include "RE/Bethesda/Detection.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	/**
	 * A NiRefObject of the engine's.
	 */
	class __declspec(novtable) DetectionState :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DetectionState };
		static constexpr auto VTABLE{ VTABLE::DetectionState };

		// members
		NiPoint3      lastSeenLocation;       // 10 - in line of sight, wherever the watcher looked
		NiPoint3      lastVisibleLocation;    // 1C
		NiPoint3      lastDetectedLocation;   // 28
		NiPoint3      detectedEventLocation;  // 34
		AITimeStamp   lastSeenTime;           // 40
		AITimeStamp   lastDetectedTime;       // 44
		AITimeStamp   detectionRunTime;       // 48
		std::int16_t  detectionValue;         // 4C
		std::int16_t  pendingValue;           // 4E
		std::uint32_t flags;                  // 50
	};
	static_assert(sizeof(DetectionState) == 0x58);
}
