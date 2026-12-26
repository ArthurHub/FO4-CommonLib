#pragma once

#include "RE/Havok/hkVector4.h"

namespace RE
{
	struct hkFourTransposedPointsf
	{
	public:
		// members
		hkVector4f vertices[3];  // 00
	};
	static_assert(sizeof(hkFourTransposedPointsf) == 0x30);
}
