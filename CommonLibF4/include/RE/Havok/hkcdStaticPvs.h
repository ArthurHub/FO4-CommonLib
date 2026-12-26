#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkcdStaticTree.h"

namespace RE
{
	struct hkcdStaticPvs
	{
	public:
		struct BlockHeader
		{
		public:
			// members
			std::uint32_t offset;  // 00
			std::uint32_t length;  // 04
		};
		static_assert(sizeof(BlockHeader) == 0x8);

		// members
		hkcdStaticTree::DefaultTreeStorage6 cells;          // 00
		std::int32_t                        bytesPerCells;  // 30
		std::int32_t                        cellsPerBlock;  // 34
		hkArray<std::uint8_t>               pvs;            // 38
		hkArray<std::uint16_t>              map;            // 48
		hkArray<BlockHeader>                blocks;         // 58
	};
	static_assert(sizeof(hkcdStaticPvs) == 0x70);
}
