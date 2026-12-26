#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	struct hknpMinMaxQuadTree
	{
	public:
		struct MinMaxLevel
		{
		public:
			// members
			hkArray<std::uint32_t> minMaxData;  // 00
			std::uint16_t          xRes;        // 10
			std::uint16_t          zRes;        // 12
		};
		static_assert(sizeof(MinMaxLevel) == 0x18);

		// members
		hkArray<MinMaxLevel> coarseTreeData;  // 00
		hkVector4f           offset;          // 10
		float                multiplier;      // 20
		float                invMultiplier;   // 24
	};
	static_assert(sizeof(hknpMinMaxQuadTree) == 0x30);
}
