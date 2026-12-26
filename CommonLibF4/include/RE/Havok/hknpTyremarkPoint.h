#pragma once

#include "RE/Havok/hkVector4.h"

namespace RE
{
	struct hknpTyremarkPoint
	{
	public:
		// members
		hkVector4f pointLeft;   // 00
		hkVector4f pointRight;  // 10
	};
	static_assert(sizeof(hknpTyremarkPoint) == 0x20);
}
