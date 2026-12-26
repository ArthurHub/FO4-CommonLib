#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkbEventBase.h"

namespace RE
{
	struct hkbEventRangeData
	{
	public:
		enum class EventRangeMode : std::int8_t
		{
			kOnEnterRange = 0,
			kWhenInRange = 1
		};

		// members
		float                               upperBound;  // 00
		hkbEventProperty                    event;       // 08
		hkEnum<EventRangeMode, std::int8_t> eventMode;   // 18
	};
	static_assert(sizeof(hkbEventRangeData) == 0x20);

	struct hkbExpressionData
	{
	public:
		enum class ExpressionEventMode : std::int8_t
		{
			kOnce = 0,
			kOnTrue = 1,
			kOnFalseToTrue = 2,
			kEveryFrameOnceTrue = 3
		};

		// members
		hkStringPtr                              expression;               // 00
		std::int32_t                             assignmentVariableIndex;  // 08
		std::int32_t                             assignmentEventIndex;     // 0C
		hkEnum<ExpressionEventMode, std::int8_t> eventMode;                // 10
		hkBool                                   raisedEvent;              // 11
		hkBool                                   wasTrueInPreviousFrame;   // 12
	};
	static_assert(sizeof(hkbExpressionData) == 0x18);
}
