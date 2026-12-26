#pragma once

namespace RE
{
	struct hkSimplePropertyValue
	{
	public:
		// members
		std::uint64_t data;  // 00
	};
	static_assert(sizeof(hkSimplePropertyValue) == 0x8);

	struct hkSimpleProperty
	{
	public:
		// members
		std::uint32_t         key;               // 00
		std::uint32_t         alignmentPadding;  // 04
		hkSimplePropertyValue value;             // 08
	};
	static_assert(sizeof(hkSimpleProperty) == 0x10);
}
