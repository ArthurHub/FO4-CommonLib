#pragma once

#include "RE/Bethesda/BSPathing.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	struct bhkPickData;
	class bhkWorld;

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSPathingSearchRayCast
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathingSearchRayCast };
		static constexpr auto VTABLE{ VTABLE::BSPathingSearchRayCast };

		// add
		virtual void Unk_00();  // 00

		// members
		BSPathingLocation                 startLocation;  // 08
		BSPathingLocation                 goalLocation;   // 38
		BSTSmartPointer<BSPathingRequest> request;        // 68
		std::int32_t                      type;           // 70 - from the start, or back from the goal
		NiPoint3                          boundsMin;      // 74
		NiPoint3                          boundsMax;      // 80
		float                             actorRadius;    // 8C - at least 32
		std::int32_t                      stackSize;      // 90
		bhkWorld*                         havokWorld;     // 98
		bhkPickData*                      pickData;       // A0
		std::int64_t                      startTime;      // A8
		std::int64_t                      timeLimit;      // B0 - in the timer's ticks
		float                             maxDrop;        // B8
		float                             maxStep;        // BC
		float                             maxJump;        // C0
	};
	static_assert(sizeof(BSPathingSearchRayCast) == 0xC8);
}
