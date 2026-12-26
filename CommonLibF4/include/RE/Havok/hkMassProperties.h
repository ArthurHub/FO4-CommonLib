#pragma once

#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	struct hkCompressedMassProperties
	{
	public:
		// members
		std::int16_t centerOfMass[4];    // 00
		std::int16_t inertia[4];         // 08
		std::int16_t majorAxisSpace[4];  // 10
		float        mass;               // 18
		float        volume;             // 1C
	};
	static_assert(sizeof(hkCompressedMassProperties) == 0x20);

	struct hkMassProperties
	{
	public:
		// members
		float      volume;         // 00
		float      mass;           // 04
		hkVector4f centerOfMass;   // 10
		hkMatrix3f inertiaTensor;  // 20
	};
	static_assert(sizeof(hkMassProperties) == 0x50);
}
