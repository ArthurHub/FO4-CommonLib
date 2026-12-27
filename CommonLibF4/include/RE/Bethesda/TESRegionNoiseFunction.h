#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) TESRegionNoiseFunction
	{
	public:
		static constexpr auto RTTI{ RTTI::TESRegionNoiseFunction };
		static constexpr auto VTABLE{ VTABLE::TESRegionNoiseFunction };

		// add
		virtual ~TESRegionNoiseFunction();  // 00

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(TESRegionNoiseFunction) == 0x10);
}
