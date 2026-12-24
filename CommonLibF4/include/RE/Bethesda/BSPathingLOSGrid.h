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
		virtual void Read();          // 01 - PDB: BSPathingLOSGrid::Read(BSPathingStreamRead&)
		virtual void Write();         // 02 - PDB: BSPathingLOSGrid::Write(BSPathingStreamWrite&)

		// members
		std::uint8_t unk08[0x20];  // 08
	};
	static_assert(sizeof(BSPathingLOSGrid) == 0x28);
}
