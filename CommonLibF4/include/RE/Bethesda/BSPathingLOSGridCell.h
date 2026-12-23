#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPathingLOSGridCell
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathingLOSGridCell };
		static constexpr auto VTABLE{ VTABLE::BSPathingLOSGridCell };

		// add
		virtual ~BSPathingLOSGridCell();  // 00
		virtual void Unk_01();            // 01 - BSPathingLOSGridCell::Read
		virtual void Unk_02();            // 02 - BSPathingLOSGridCell::Write

		// members
		std::uint8_t unk08[0x30];  // 08
	};
	static_assert(sizeof(BSPathingLOSGridCell) == 0x38);
}
