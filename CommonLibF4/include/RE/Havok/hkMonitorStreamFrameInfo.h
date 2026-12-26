#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	struct hkMonitorStreamFrameInfo
	{
	public:
		enum class AbsoluteTimeCounter : std::uint32_t
		{
			kTimer0 = 0,
			kTimer1 = 1,
			kNotTimed = 4294967295
		};

		// members
		hkStringPtr                                heading;              // 00
		std::int32_t                               indexOfTimer0;        // 08
		std::int32_t                               indexOfTimer1;        // 0C
		hkEnum<AbsoluteTimeCounter, std::uint32_t> absoluteTimeCounter;  // 10
		float                                      timerFactor0;         // 14
		float                                      timerFactor1;         // 18
		std::int32_t                               threadId;             // 1C
		std::int32_t                               frameStreamStart;     // 20
		std::int32_t                               frameStreamEnd;       // 24
	};
	static_assert(sizeof(hkMonitorStreamFrameInfo) == 0x28);

	struct hkMonitorStreamStringMap
	{
	public:
		struct StringMap
		{
		public:
			// members
			std::uint64_t id;      // 00
			hkStringPtr   string;  // 08
		};
		static_assert(sizeof(StringMap) == 0x10);

		// members
		hkArray<StringMap> map;  // 00
	};
	static_assert(sizeof(hkMonitorStreamStringMap) == 0x10);
}
