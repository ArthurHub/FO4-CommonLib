#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPathingSearchRayCast
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathingSearchRayCast };
		static constexpr auto VTABLE{ VTABLE::BSPathingSearchRayCast };

		// add
		virtual void Unk_00();  // 00

		// members
		std::uint8_t unk08[0xC0];  // 08
	};
	static_assert(sizeof(BSPathingSearchRayCast) == 0xC8);
}
