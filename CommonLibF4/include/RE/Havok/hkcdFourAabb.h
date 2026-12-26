#pragma once

#include "RE/Havok/hkVector4.h"

namespace RE
{
	struct hkcdFourAabb
	{
	public:
		enum class BoundIndex : std::int32_t
		{
			kXMin = 0,
			kXMax = 1,
			kYMin = 2,
			kYMax = 3,
			kZMin = 4,
			kZMax = 5
		};

		// members
		hkVector4f lx;  // 00
		hkVector4f hx;  // 10
		hkVector4f ly;  // 20
		hkVector4f hy;  // 30
		hkVector4f lz;  // 40
		hkVector4f hz;  // 50
	};
	static_assert(sizeof(hkcdFourAabb) == 0x60);
}
