#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPathingLOSGridMap
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathingLOSGridMap };
		static constexpr auto VTABLE{ VTABLE::BSPathingLOSGridMap };

		// add
		virtual void Unk_00();  // 00
		virtual void Unk_01();  // 01 - BSPathingLOSGridMap::Read
		virtual void Unk_02();  // 02 - BSPathingLOSGridMap::Write

		// members
		std::uint8_t unk08[0x80];  // 08
	};
	static_assert(sizeof(BSPathingLOSGridMap) == 0x88);
}
