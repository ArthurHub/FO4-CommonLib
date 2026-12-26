#pragma once

namespace RE
{
	struct hkMultiThreadCheck
	{
	public:
		enum class AccessType : std::int32_t
		{
			kIgnore = 0,
			kRo = 1,
			kRw = 2
		};

		enum class ReadMode : std::int32_t
		{
			kThisObjectOnly = 0,
			kRecursive = 1
		};

		// members
		std::uint32_t threadId;      // 00
		std::int32_t  stackTraceId;  // 04
		std::uint16_t markCount;     // 08
		std::uint16_t markBitStack;  // 0A
	};
	static_assert(sizeof(hkMultiThreadCheck) == 0xC);
}
