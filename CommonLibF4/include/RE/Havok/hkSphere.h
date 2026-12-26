#pragma once

#include "RE/Havok/hkVector4.h"

namespace RE
{
	struct hkSphere
	{
	public:
		// members
		hkVector4f pos;  // 00
	};
	static_assert(sizeof(hkSphere) == 0x10);
}
