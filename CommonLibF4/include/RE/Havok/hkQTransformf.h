#pragma once

#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	struct hkQTransformf
	{
	public:
		// members
		hkQuaternionf rotation;     // 00
		hkVector4f    translation;  // 10
	};
	static_assert(sizeof(hkQTransformf) == 0x20);
}
