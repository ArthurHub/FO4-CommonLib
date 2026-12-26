#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseObject.h"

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

		// members
		hkArray<std::byte> links;     // 08 - the pairs of cells solved together, element type unproven
		std::int32_t       type;      // 18
		std::int32_t       numCells;  // 1C
		std::int32_t       numLinks;  // 20
		std::uint32_t      pad24;     // 24
	};
	static_assert(sizeof(hknpSpaceSplitter) == 0x28);

	/**
	 * A hknpSpaceSplitter of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpDynamicSpaceSplitter :
		public hknpSpaceSplitter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpDynamicSpaceSplitter };
		static constexpr auto VTABLE{ VTABLE::hknpDynamicSpaceSplitter };

		// members
		std::uint8_t unk28[0x148];  // 28
	};
	static_assert(sizeof(hknpDynamicSpaceSplitter) == 0x170);

	/**
	 * A hknpSpaceSplitter of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpGridSpaceSplitter :
		public hknpSpaceSplitter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpGridSpaceSplitter };
		static constexpr auto VTABLE{ VTABLE::hknpGridSpaceSplitter };

		// members
		std::uint8_t unk28[0x68];  // 28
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
}
