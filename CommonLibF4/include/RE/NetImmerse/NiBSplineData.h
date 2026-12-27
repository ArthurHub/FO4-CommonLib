#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) NiBSplineData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiBSplineData };
		static constexpr auto VTABLE{ VTABLE::NiBSplineData };

		// members
		float*        controlPoints;            // 10
		std::int16_t* compactControlPoints;     // 18 - the same as 16-bit values, scaled by the interpolator
		std::uint32_t numControlPoints;         // 20
		std::uint32_t numCompactControlPoints;  // 24
	};
	static_assert(sizeof(NiBSplineData) == 0x28);
}
