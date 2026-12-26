#pragma once

namespace RE
{
	struct hkUuid
	{
	public:
		// members
		std::uint32_t data[4];  // 00
	};
	static_assert(sizeof(hkUuid) == 0x10);
}
