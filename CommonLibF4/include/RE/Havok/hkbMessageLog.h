#pragma once

namespace RE
{
	struct hkbMessageLog
	{
	public:
		// members
		void*        messages;     // 00
		std::int32_t maxMessages;  // 08
	};
	static_assert(sizeof(hkbMessageLog) == 0x10);
}
