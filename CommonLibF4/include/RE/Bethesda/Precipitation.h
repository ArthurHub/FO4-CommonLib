#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) Precipitation
	{
	public:
		static constexpr auto RTTI{ RTTI::Precipitation };
		static constexpr auto VTABLE{ VTABLE::Precipitation };

		// add
		virtual ~Precipitation();  // 00

		// members
		std::uint8_t unk08[0x98];  // 08
	};
	static_assert(sizeof(Precipitation) == 0xA0);
}
