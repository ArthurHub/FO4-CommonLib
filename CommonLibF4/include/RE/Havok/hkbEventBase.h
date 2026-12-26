#pragma once

namespace RE
{
	class hkbEventPayload;

	struct hkbEventBase
	{
	public:
		enum class SystemEventIds : std::int32_t
		{
			kEventIdNull = -1
		};

		// members
		std::int32_t     id;       // 00 - default -1
		hkbEventPayload* payload;  // 08
	};
	static_assert(sizeof(hkbEventBase) == 0x10);

	struct hkbEventProperty :
		public hkbEventBase  // 00
	{
	public:
	};
	static_assert(sizeof(hkbEventProperty) == 0x10);
}
