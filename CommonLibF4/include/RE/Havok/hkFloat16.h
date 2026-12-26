#pragma once

namespace RE
{
	struct hkFloat16
	{
	public:
		// members
		std::uint16_t value;  // 00
	};
	static_assert(sizeof(hkFloat16) == 0x2);

	struct hkFloat16Transform
	{
	public:
		// members
		hkFloat16 elements[12];  // 00
	};
	static_assert(sizeof(hkFloat16Transform) == 0x18);
}
