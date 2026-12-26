#pragma once

#include "RE/Havok/hknpAction.h"

namespace RE
{
	struct hknpBinaryAction :
		public hknpAction  // 00
	{
	public:
		// members
		std::uint32_t bodyIdA;  // 18
		std::uint32_t bodyIdB;  // 1C
	};
	static_assert(sizeof(hknpBinaryAction) == 0x20);
}
