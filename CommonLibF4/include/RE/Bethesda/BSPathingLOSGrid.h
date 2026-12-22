#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPathingLOSGrid
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathingLOSGrid };
		static constexpr auto VTABLE{ VTABLE::BSPathingLOSGrid };

		// add
		virtual ~BSPathingLOSGrid();  // 00
		virtual void Unk_01();        // 01 - BSPathingLOSGrid::Read
		virtual void Unk_02();        // 02 - BSPathingLOSGrid::Write

		// members
		std::uint8_t unk08[0x20];  // 08
	};
	static_assert(sizeof(BSPathingLOSGrid) == 0x28);
}
