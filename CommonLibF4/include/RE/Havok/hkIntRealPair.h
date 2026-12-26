#pragma once

namespace RE
{
	struct hkIntRealPair
	{
	public:
		// members
		std::int32_t key;    // 00
		float        value;  // 04
	};
	static_assert(sizeof(hkIntRealPair) == 0x8);
}
