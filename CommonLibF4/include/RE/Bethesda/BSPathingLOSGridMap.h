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
		virtual void Read();    // 01 - PDB: BSPathingLOSGridMap::Read(BSPathingStreamRead&)
		virtual void Write();   // 02 - PDB: BSPathingLOSGridMap::Write(BSPathingStreamWrite&)

		// members
		std::uint8_t unk08[0x80];  // 08
	};
	static_assert(sizeof(BSPathingLOSGridMap) == 0x88);
}
