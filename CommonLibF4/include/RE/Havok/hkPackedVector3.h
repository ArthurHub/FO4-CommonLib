#pragma once

namespace RE
{
	struct hkPackedVector3
	{
	public:
		// members
		alignas(0x8) std::int16_t values[4];  // 00
	};
	static_assert(sizeof(hkPackedVector3) == 0x8);

	struct hkPackedVector8_3
	{
	public:
		// members
		std::int8_t values[4];  // 00
	};
	static_assert(sizeof(hkPackedVector8_3) == 0x4);
}
