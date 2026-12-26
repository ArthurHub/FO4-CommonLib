#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * Splits the world's bodies in cells that can be solved at the same time: hknpWorld::spaceSplitter.
	 */
	class __declspec(novtable) hknpSpaceSplitter :
		public hkBaseObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSpaceSplitter };
		static constexpr auto VTABLE{ VTABLE::hknpSpaceSplitter };

		// add
		virtual void OnShiftWorld();  // 02 - PDB: hknpGridSpaceSplitter::onShiftWorld(hkVector4f&)

		/**
		 * Two cells, one twice for the pairs inside it.
		 */
		struct Link
		{
		public:
			// members
			std::uint8_t cellA;  // 0
			std::uint8_t cellB;  // 1
		};
		static_assert(sizeof(Link) == 0x2);

		// members
		hkArray<Link> links;     // 08 - the pairs of cells solved together. RETYPED: was an hkArray<std::byte>
		std::int32_t  type;      // 18 - 0 a single cell, 1 dynamic, 2 a grid
		std::int32_t  numCells;  // 1C
		std::int32_t  numLinks;  // 20
		std::uint32_t pad24;     // 24
	};
	static_assert(sizeof(hknpSpaceSplitter) == 0x28);

	/**
	 * A hknpSpaceSplitter of the engine's. The game's: cells around centres that follow the moving bodies; a body is in
	 * the cell of the closest one.
	 */
	class __declspec(novtable) hknpDynamicSpaceSplitter :
		public hknpSpaceSplitter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpDynamicSpaceSplitter };
		static constexpr auto VTABLE{ VTABLE::hknpDynamicSpaceSplitter };

		// members
		std::int32_t  numBodies;            // 028 - in all cells
		std::int32_t  numBodiesInCell[16];  // 02C
		std::uint32_t pad06C;               // 06C
		hkVector4f    cellCentres[16];      // 070 - w is 0 for the used ones
	};
	static_assert(sizeof(hknpDynamicSpaceSplitter) == 0x170);

	/**
	 * A hknpSpaceSplitter of the engine's. Cells of a fixed size in two directions, repeated without end.
	 */
	class __declspec(novtable) hknpGridSpaceSplitter :
		public hknpSpaceSplitter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpGridSpaceSplitter };
		static constexpr auto VTABLE{ VTABLE::hknpGridSpaceSplitter };

		// members
		std::uint64_t pad28;            // 28
		hkVector4f    worldShift;       // 30 - the sum of the world's shifts
		hkVector4f    offsets[2];       // 40 - by direction
		hkVector4f    directions[2];    // 60 - the x and the y axis over the cell's size
		std::int32_t  numCellsPerSide;  // 80
		std::int32_t  cellMask;         // 84 - numCellsPerSide - 1
		std::uint64_t pad88;            // 88
	};
	static_assert(sizeof(hknpGridSpaceSplitter) == 0x90);

	/**
	 * A hknpSpaceSplitter of the engine's. It adds no fields to hknpSpaceSplitter.
	 */
	class __declspec(novtable) hknpSingleCellSpaceSplitter :
		public hknpSpaceSplitter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSingleCellSpaceSplitter };
		static constexpr auto VTABLE{ VTABLE::hknpSingleCellSpaceSplitter };
	};
	static_assert(sizeof(hknpSingleCellSpaceSplitter) == 0x28);

	/**
	 * What one thread adds up for one cell of hknpDynamicSpaceSplitter while it integrates: the next step's centre.
	 */
	struct hknpSpaceSplitterData
	{
	public:
		struct Cell
		{
		public:
			// members
			std::int64_t sumOfPositions[3];  // 00 - in the units of hkIntSpaceUtil
			std::int64_t numBodies;          // 18
		};
		static_assert(sizeof(Cell) == 0x20);

		// members
		Cell cells[16];  // 000
	};
	static_assert(sizeof(hknpSpaceSplitterData) == 0x200);
}
