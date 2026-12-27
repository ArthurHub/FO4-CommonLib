#pragma once

#include "RE/Bethesda/BSTArray.h"

namespace RE
{
	class BSNavmeshInfo;
	class BSPathingLOSGridCell;

	/**
	 * A class of the engine's.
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
		BSTArray<BSPathingLOSGridCell*> cells;        // 08
		BSNavmeshInfo*                  navmeshInfo;  // 20
	};
	static_assert(sizeof(BSPathingLOSGrid) == 0x28);
}
