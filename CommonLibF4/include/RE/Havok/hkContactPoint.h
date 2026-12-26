#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	struct hkContactPoint
	{
	public:
		// members
		hkVector4f position;          // 00
		hkVector4f separatingNormal;  // 10
	};
	static_assert(sizeof(hkContactPoint) == 0x20);

	struct hkContactPointMaterial
	{
	public:
		enum class FlagEnum : std::uint32_t
		{
			kIsNew = 1u << 0,
			kUsesSolverPath2 = 1u << 1,
			kBreakoffObjectIdSmaller = 1u << 2,
			kIsDisabled = 1u << 3
		};

		// members
		std::uint64_t userData;     // 00
		hkUFloat8     friction;     // 08
		std::uint8_t  restitution;  // 09
		hkUFloat8     maxImpulse;   // 0A
		std::uint8_t  flags;        // 0B
	};
	static_assert(sizeof(hkContactPointMaterial) == 0x10);
}
