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
		virtual void Read();              // 01 - PDB: BSPathingLOSGridCell::Read(BSPathingStreamRead&)
		virtual void Write();             // 02 - PDB: BSPathingLOSGridCell::Write(BSPathingStreamWrite&)

		// members
		std::uint8_t unk08[0x30];  // 08
	};
	static_assert(sizeof(BSPathingLOSGridCell) == 0x38);
}
