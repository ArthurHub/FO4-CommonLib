#pragma once

#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hkAabb
	{
	public:
		/**
		 * Whether min and max have no NaN in x, y, z and min is at most max on each of them.
		 */
		[[nodiscard]] bool IsValid() const
		{
			using func_t = decltype(&hkAabb::IsValid);
			static REL::Relocation<func_t> func{ REL::RelocationID(181024, 2257192) };  // VR: tested
			return func(this);
		}

		// members
		hkVector4f min;  // 00
		hkVector4f max;  // 10
	};
	static_assert(sizeof(hkAabb) == 0x20);

	/**
	 * A box in the broad phase's 16-bit coordinates. hkIntSpaceUtil holds the factors to and from Havok's. Havok reads it as one
	 * aligned register, so a copy at an address that isn't a multiple of 16 crashes.
	 */
	class alignas(0x10) hkAabb16
	{
	public:
		// members
		std::uint16_t min[3];  // 00
		std::uint16_t key;     // 06
		std::uint16_t max[3];  // 08
		std::uint16_t key1;    // 0E
	};
	static_assert(sizeof(hkAabb16) == 0x10);

	/**
	 * The broad phase's grid: a coordinate is a 16-bit one times bitScaleInv, minus bitOffsetLow.
	 */
	class hkIntSpaceUtil
	{
	public:
		// members
		hkVector4f bitOffsetLow;   // 00
		hkVector4f bitOffsetHigh;  // 10
		hkVector4f bitScale;       // 20
		hkVector4f bitScaleInv;    // 30
		hkAabb     aabb;           // 40
	};
	static_assert(sizeof(hkIntSpaceUtil) == 0x60);
}
