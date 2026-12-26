#pragma once

namespace RE
{
	struct hkAabbHalf
	{
	public:
		// members
		std::uint16_t data[8];  // 00
	};
	static_assert(sizeof(hkAabbHalf) == 0x10);

	struct hkAabbUint32
	{
	public:
		// members
		alignas(0x10) std::uint32_t min[3];  // 00
		std::uint8_t  expansionMin[3];       // 0C
		std::uint8_t  expansionShift;        // 0F
		std::uint32_t max[3];                // 10
		std::uint8_t  expansionMax[3];       // 1C
		std::uint8_t  shapeKeyByte;          // 1F
	};
	static_assert(sizeof(hkAabbUint32) == 0x20);
}
