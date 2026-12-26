#pragma once

#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hkMatrix4f
	{
	public:
		// members
		hkVector4f col[4];  // 00
	};
	static_assert(sizeof(hkMatrix4f) == 0x40);

	using hkMatrix4 = hkMatrix4f;
}
